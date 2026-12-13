#pragma once

#include "textsearch/Analyzer.hpp"
#include "textsearch/Document.hpp"
#include "textsearch/DocumentStore.hpp"
#include "textsearch/Interfaces.hpp"
#include "textsearch/InvertedIndex.hpp"
#include "textsearch/Scorer.hpp"
#include "textsearch/Search.hpp"
#include "textsearch/Types.hpp"

#include <filesystem>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace textsearch {

class Config;

/// Everything the service reads from the configuration file.
struct ServiceSettings {
    std::filesystem::path dataDirectory = "data";
    std::filesystem::path indexFile = "data/index.bin";
    std::string ranking = "tfidf";
    AnalyzerSettings analyzer;

    /// Keys: data_dir, index_file, ranking, lowercase, remove_stopwords,
    /// remove_punctuation, stemming, stopwords_file, stemwords_executable,
    /// stemmer_language.
    [[nodiscard]] static ServiceSettings fromConfig(const Config& config);
};

/// Facade over the text-search engine: the single entry point used by the
/// test driver and (later) the gRPC server.
///
/// On construction it loads persisted documents and the binary index; if
/// the index file is missing, unreadable, stale or was built with other
/// preprocessing settings, it is rebuilt from the documents.
class TextSearchService final : public Printable {
public:
    explicit TextSearchService(ServiceSettings settings, std::ostream& log = std::clog);

    [[nodiscard]] static std::unique_ptr<TextSearchService> fromConfigFile(
        const std::filesystem::path& configFile, std::ostream& log = std::clog);

    TextSearchService(const TextSearchService&) = delete;
    TextSearchService& operator=(const TextSearchService&) = delete;
    ~TextSearchService() override = default;

    /// Stores and indexes a document; returns its new identifier.
    /// Throws InvalidArgumentError for an empty title or text.
    DocId upload(std::string title, std::string text);

    /// Ranked conjunctive search over live documents.
    /// Throws InvalidQueryError if no searchable terms remain after
    /// preprocessing, InvalidArgumentError if maxResults is 0.
    [[nodiscard]] std::vector<SearchResult> search(const SearchQuery& query) const;

    /// A live document. Throws DocumentNotFoundError if absent or deleted.
    [[nodiscard]] const Document& document(DocId id) const;

    /// Marks a live document as deleted. Throws DocumentNotFoundError.
    void remove(DocId id);

    /// Discards the in-memory index, re-indexes every live document and saves.
    void rebuildIndex();
    void saveIndex() const;

    [[nodiscard]] const InvertedIndex& index() const noexcept { return index_; }
    [[nodiscard]] const DocumentStore& documents() const noexcept { return store_; }
    [[nodiscard]] const Analyzer& analyzer() const noexcept { return *analyzer_; }
    [[nodiscard]] const Scorer& scorer() const noexcept { return *scorer_; }
    [[nodiscard]] const ServiceSettings& settings() const noexcept { return settings_; }

    void print(std::ostream& os) const override;

private:
    void loadOrRebuildIndex();
    [[nodiscard]] std::size_t liveDocumentFrequency(const PostingsList& postings) const;
    [[nodiscard]] std::vector<std::string> matchingSegments(const Document& document,
                                                            const Tokens& queryTerms) const;

    ServiceSettings settings_;
    std::ostream& log_;
    std::unique_ptr<Analyzer> analyzer_; // polymorphic pipeline, owned
    std::unique_ptr<Scorer> scorer_;     // polymorphic ranking strategy, owned
    DocumentStore store_;
    InvertedIndex index_;
};

} // namespace textsearch
