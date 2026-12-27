#include "textsearch/TextSearchService.hpp"

#include "textsearch/Config.hpp"
#include "textsearch/Exceptions.hpp"
#include "textsearch/TextUtils.hpp"

#include <algorithm>
#include <string_view>
#include <unordered_set>
#include <utility>

namespace fs = std::filesystem;

namespace textsearch {

// ---- ServiceSettings -------------------------------------------------------

ServiceSettings ServiceSettings::fromConfig(const Config& config) {
    ServiceSettings settings;
    settings.dataDirectory = config.getPath("data_dir", settings.dataDirectory);
    // dataDirectory is already resolved, so the default must not be resolved again.
    settings.indexFile = config.contains("index_file")
                             ? config.getPath("index_file", settings.indexFile)
                             : settings.dataDirectory / "index.bin";
    settings.ranking = config.getString("ranking", settings.ranking);
    settings.analyzer = AnalyzerSettings::fromConfig(config);
    return settings;
}

// ---- construction / persistence --------------------------------------------

TextSearchService::TextSearchService(ServiceSettings settings, std::ostream& log)
    : settings_(std::move(settings)),
      log_(log),
      analyzer_(Analyzer::create(settings_.analyzer)),
      scorer_(Scorer::create(settings_.ranking)),
      store_(settings_.dataDirectory / "documents") {
    const std::size_t loaded = store_.loadAll();
    log_ << "[textsearch] loaded " << loaded << " document(s) (" << store_.liveCount()
         << " live) from " << store_.directory().string() << '\n';
    loadOrRebuildIndex();
}

std::unique_ptr<TextSearchService> TextSearchService::fromConfigFile(const fs::path& configFile,
                                                                     std::ostream& log) {
    const Config config = Config::fromFile(configFile);
    return std::make_unique<TextSearchService>(ServiceSettings::fromConfig(config), log);
}

void TextSearchService::loadOrRebuildIndex() {
    const std::string signature = analyzer_->signature();

    if (!fs::exists(settings_.indexFile)) {
        log_ << "[textsearch] index file " << settings_.indexFile.string()
             << " not found; rebuilding from documents\n";
        rebuildIndex();
        return;
    }
    try {
        index_ = InvertedIndex::loadFromFile(settings_.indexFile, signature); // move-assigned
    } catch (const PersistenceError& e) { // includes IndexMismatchError
        log_ << "[textsearch] cannot use index file: " << e.what() << "; rebuilding\n";
        rebuildIndex();
        return;
    }

    // An unknown document means other data, or an upload that failed after saving the index.
    for (const DocId id : index_.documents()) {
        if (store_.find(id) == nullptr) {
            log_ << "[textsearch] index refers to unknown document " << id << "; rebuilding\n";
            rebuildIndex();
            return;
        }
    }

    // Catch up on live documents persisted after the index was last saved
    // (e.g. a document file was added while the service was stopped).
    std::vector<const Document*> missing;
    for (const auto& [id, document] : store_.documents()) {
        if (!document->isDeleted() && !index_.containsDocument(id)) {
            missing.push_back(document.get());
        }
    }
    if (!missing.empty()) {
        std::vector<std::string_view> texts;
        for (const Document* document : missing) {
            texts.emplace_back(document->text());
        }
        const TokenBatch terms = analyzer_->analyzeAll(texts);
        for (std::size_t i = 0; i < missing.size(); ++i) {
            index_.addDocument(missing[i]->id(), terms[i]);
        }
        log_ << "[textsearch] indexed " << missing.size() << " document(s) missing from the index\n";
        saveIndex();
    }
    log_ << "[textsearch] loaded index: " << index_.termCount() << " term(s), "
         << index_.documentCount() << " document(s)\n";
}

void TextSearchService::rebuildIndex() {
    // Build a fresh index and move it in only when complete, so a failure
    // (e.g. the stemmer breaking) leaves the current index untouched.
    InvertedIndex rebuilt;
    rebuilt.setSignature(analyzer_->signature());

    std::vector<const Document*> live;
    std::vector<std::string_view> texts;
    for (const auto& [id, document] : store_.documents()) {
        if (!document->isDeleted()) {
            live.push_back(document.get());
            texts.emplace_back(document->text());
        }
    }
    const TokenBatch terms = analyzer_->analyzeAll(texts); // one stemmer run for everything
    for (std::size_t i = 0; i < live.size(); ++i) {
        rebuilt.addDocument(live[i]->id(), terms[i]);
    }
    index_ = std::move(rebuilt);
    saveIndex();
    log_ << "[textsearch] rebuilt index: " << index_.termCount() << " term(s), "
         << index_.documentCount() << " document(s)\n";
}

void TextSearchService::saveIndex() const {
    index_.saveToFile(settings_.indexFile);
}

// ---- operations ------------------------------------------------------------

DocId TextSearchService::upload(std::string title, std::string text) {
    if (text::trim(title).empty()) {
        throw InvalidArgumentError("document title must not be empty");
    }
    if (text::trim(text).empty()) {
        throw InvalidArgumentError("document text must not be empty");
    }
    InvertedIndex updated = index_; // copy, persist, then commit: a failed upload stores nothing
    updated.addDocument(store_.nextId(), analyzer_->analyze(text)); // incremental index update
    updated.saveToFile(settings_.indexFile);
    const Document& document = store_.add(std::move(title), std::move(text));
    index_ = std::move(updated);
    return document.id();
}

const Document& TextSearchService::document(DocId id) const {
    const Document* document = store_.find(id);
    if (document == nullptr || document->isDeleted()) {
        throw DocumentNotFoundError(id);
    }
    return *document;
}

void TextSearchService::remove(DocId id) {
    store_.markDeleted(id); // postings stay; searches filter deleted ids
}

std::size_t TextSearchService::liveDocumentFrequency(const PostingsList& postings) const {
    return static_cast<std::size_t>(std::count_if(
        postings.begin(), postings.end(),
        [this](const Posting& posting) { return store_.isLive(posting.docId); }));
}

std::vector<SearchResult> TextSearchService::search(const SearchQuery& query) const {
    if (query.keywords.empty()) {
        throw InvalidArgumentError("query must contain at least one keyword");
    }
    if (query.maxResults.has_value() && *query.maxResults == 0) {
        throw InvalidArgumentError("maximum number of results must be positive");
    }

    // 1. Preprocess the query exactly like documents, dropping duplicates.
    std::string joined;
    for (const std::string& keyword : query.keywords) {
        joined += keyword;
        joined += ' ';
    }
    Tokens terms;
    std::unordered_set<std::string> seen;
    for (std::string& term : analyzer_->analyze(joined)) {
        if (seen.insert(term).second) {
            terms.push_back(std::move(term));
        }
    }
    if (terms.empty()) {
        throw InvalidQueryError("query has no searchable terms after preprocessing "
                                "(only stop words or punctuation?)");
    }

    // 2. Look up each term's postings; an unknown term means no document
    //    can contain all of them.
    std::vector<const PostingsList*> lists;
    for (const std::string& term : terms) {
        const PostingsList* postings = index_.postings(term);
        if (postings == nullptr) {
            return {};
        }
        lists.push_back(postings);
    }

    // 3. Intersect, shortest list first (Manning et al., Section 1.3).
    std::vector<const PostingsList*> byFrequency = lists;
    std::sort(byFrequency.begin(), byFrequency.end(), [](const auto* a, const auto* b) {
        return a->documentFrequency() < b->documentFrequency();
    });
    PostingsList candidates = *byFrequency.front();
    for (std::size_t i = 1; i < byFrequency.size() && !candidates.empty(); ++i) {
        candidates &= *byFrequency[i];
    }

    // 4. Score the live matches. df and N only count live documents, so
    //    deleted documents do not distort the idf weights.
    const std::size_t collectionSize = store_.liveCount();
    std::vector<std::size_t> documentFrequencies;
    for (const PostingsList* postings : lists) {
        documentFrequencies.push_back(liveDocumentFrequency(*postings));
    }

    std::vector<SearchResult> results;
    for (const Posting& candidate : candidates) {
        const Document* document = store_.find(candidate.docId);
        if (document == nullptr || document->isDeleted()) {
            continue;
        }
        std::vector<TermStatistics> statistics;
        for (std::size_t t = 0; t < lists.size(); ++t) {
            statistics.push_back({lists[t]->find(candidate.docId)->termFrequency,
                                  documentFrequencies[t], collectionSize});
        }
        results.push_back({document->id(), document->title(), scorer_->score(statistics), {}});
    }

    // 5. Rank (SearchResult::operator<), limit, then attach segments only
    //    for the results actually returned.
    std::sort(results.begin(), results.end());
    if (query.maxResults.has_value() && results.size() > *query.maxResults) {
        results.resize(*query.maxResults);
    }
    if (query.includeSegments) {
        for (SearchResult& result : results) {
            result.segments = matchingSegments(*store_.find(result.id), terms);
        }
    }
    return results;
}

std::vector<std::string> TextSearchService::matchingSegments(const Document& document,
                                                             const Tokens& queryTerms) const {
    std::vector<std::string> sentences = text::splitSentences(document.text());
    const std::vector<std::string_view> views(sentences.begin(), sentences.end());
    const TokenBatch sentenceTerms = analyzer_->analyzeAll(views);
    const std::unordered_set<std::string> wanted(queryTerms.begin(), queryTerms.end());

    std::vector<std::string> segments;
    for (std::size_t i = 0; i < sentences.size(); ++i) {
        const bool matches = std::any_of(sentenceTerms[i].begin(), sentenceTerms[i].end(),
                                         [&](const std::string& t) { return wanted.contains(t); });
        if (matches) {
            segments.push_back(std::move(sentences[i]));
        }
    }
    return segments;
}

void TextSearchService::print(std::ostream& os) const {
    os << "TextSearchService\n"
       << "  data directory : " << settings_.dataDirectory.string() << '\n'
       << "  index file     : " << settings_.indexFile.string() << '\n'
       << "  ranking        : " << scorer_->name() << '\n'
       << "  " << *analyzer_ << '\n'
       << "  documents      : " << store_.size() << " (" << store_.liveCount() << " live)\n"
       << "  index          : " << index_.termCount() << " term(s), " << index_.postingCount()
       << " posting(s)\n";
}

} // namespace textsearch
