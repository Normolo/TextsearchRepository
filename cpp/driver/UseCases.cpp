#include "UseCases.hpp"

#include "Fixtures.hpp"
#include "Reporter.hpp"

#include "textsearch/Config.hpp"
#include "textsearch/Document.hpp"
#include "textsearch/Exceptions.hpp"
#include "textsearch/Scorer.hpp"
#include "textsearch/Stemmer.hpp"
#include "textsearch/TextSearchService.hpp"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <initializer_list>
#include <iomanip>
#include <iterator>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace fs = std::filesystem;
using namespace textsearch;

namespace driver {

namespace {

using Overrides = std::vector<std::pair<std::string, std::string>>;
using Ids = std::vector<DocId>;

// ============================================================================
// Helpers
// ============================================================================

std::string join(const std::vector<std::string>& items, std::string_view separator = ", ") {
    std::string out;
    for (std::size_t i = 0; i < items.size(); ++i) {
        if (i > 0) {
            out += separator;
        }
        out += items[i];
    }
    return out;
}

std::string formatTokens(const Tokens& tokens) {
    return "[" + join(tokens) + "]";
}

std::string formatIds(const Ids& ids) {
    std::vector<std::string> parts;
    for (const DocId id : ids) {
        parts.push_back(std::to_string(id));
    }
    return "[" + join(parts) + "]";
}

std::string fixed4(double value) {
    std::ostringstream os;
    os << std::fixed << std::setprecision(4) << value;
    return os.str();
}

bool near(double a, double b) {
    return std::abs(a - b) < 1e-9;
}

bool contains(std::string_view haystack, std::string_view needle) {
    return haystack.find(needle) != std::string_view::npos;
}

Ids idsOf(const std::vector<SearchResult>& results) {
    Ids ids;
    for (const SearchResult& result : results) {
        ids.push_back(result.id);
    }
    return ids;
}

Ids sortedIdsOf(const std::vector<SearchResult>& results) {
    Ids ids = idsOf(results);
    std::sort(ids.begin(), ids.end());
    return ids;
}

SearchQuery makeQuery(std::vector<std::string> keywords,
                      std::optional<std::size_t> maxResults = std::nullopt,
                      bool includeSegments = false) {
    SearchQuery query;
    query.keywords = std::move(keywords);
    query.maxResults = maxResults;
    query.includeSegments = includeSegments;
    return query;
}

PostingsList makePostings(std::initializer_list<Posting> postings) {
    return PostingsList(std::vector<Posting>(postings));
}

std::string readFile(const fs::path& path) {
    std::ifstream in(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

void writeFile(const fs::path& path, std::string_view content) {
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    out << content;
}

std::string listDirectory(const fs::path& dir) {
    std::vector<std::string> lines;
    for (const auto& entry : fs::recursive_directory_iterator(dir)) {
        if (entry.is_regular_file()) {
            std::ostringstream line;
            line << std::left << std::setw(24) << fs::relative(entry.path(), dir).generic_string()
                 << std::right << std::setw(6) << entry.file_size() << " bytes";
            lines.push_back(line.str());
        }
    }
    std::sort(lines.begin(), lines.end());
    return join(lines, "\n");
}

std::string hexDump(std::string_view bytes, std::size_t limit) {
    std::ostringstream os;
    const std::size_t count = std::min(limit, bytes.size());
    for (std::size_t offset = 0; offset < count; offset += 16) {
        os << std::hex << std::setfill('0') << std::setw(8) << offset << "  ";
        std::string ascii;
        for (std::size_t i = 0; i < 16; ++i) {
            if (offset + i < count) {
                const auto c = static_cast<unsigned char>(bytes[offset + i]);
                os << std::setw(2) << static_cast<int>(c) << ' ';
                ascii += (c >= 32 && c < 127) ? static_cast<char>(c) : '.';
            } else {
                os << "   ";
            }
        }
        os << std::dec << std::setfill(' ') << ' ' << ascii << '\n';
    }
    return os.str();
}

/// Writes `<dir>/<configName>` (defaults plus overrides) and starts the
/// service from it, showing the configuration and the service's log.
std::unique_ptr<TextSearchService> openService(Reporter& r, const fs::path& dir,
                                               const Overrides& overrides = {},
                                               const std::string& configName = "textsearch.conf") {
    fs::create_directories(dir);
    Overrides settings{
        {"data_dir", "data"},
        {"stopwords_file", fs::relative("stopwords_en.txt", dir).generic_string()},
        {"ranking", "tfidf"},
    };
    for (const auto& [key, value] : overrides) {
        const auto it = std::find_if(settings.begin(), settings.end(),
                                     [&key](const auto& kv) { return kv.first == key; });
        if (it != settings.end()) {
            it->second = value;
        } else {
            settings.emplace_back(key, value);
        }
    }
    std::string content;
    std::vector<std::string> summary;
    for (const auto& [key, value] : settings) {
        content += key + " = " + value + "\n";
        summary.push_back(key + "=" + value);
    }
    const fs::path configPath = dir / configName;
    writeFile(configPath, content);

    r.operation("TextSearchService::fromConfigFile(configFile, log)");
    r.input("configFile", configPath.generic_string());
    r.input("settings", join(summary));
    try {
        auto service = TextSearchService::fromConfigFile(configPath, r.serviceLog());
        r.showServiceLog();
        return service;
    } catch (...) {
        r.showServiceLog();
        throw;
    }
}

/// Uploads the five fixture documents; returns their identifiers.
Ids uploadFixtures(Reporter& r, TextSearchService& service) {
    r.operation("TextSearchService::upload(title, text)   [x5 fixture documents]");
    std::vector<std::string> titles;
    Ids ids;
    for (const FixtureDocument& fixture : kFixtures) {
        titles.push_back(quoted(fixture.title));
        ids.push_back(service.upload(std::string(fixture.title), std::string(fixture.text)));
    }
    r.input("titles", join(titles));
    r.returns(formatIds(ids));
    return ids;
}

std::vector<SearchResult> runSearch(Reporter& r, const TextSearchService& service,
                                    const SearchQuery& query) {
    r.operation("TextSearchService::search(query)");
    r.input("query", query);
    auto results = service.search(query);
    r.results(results);
    return results;
}

template <typename Expected>
void searchExpectingError(Reporter& r, const TextSearchService& service, const SearchQuery& query,
                          std::string_view expectedName) {
    r.operation("TextSearchService::search(query)");
    r.input("query", query);
    expectThrows<Expected>(r, expectedName, [&] { (void)service.search(query); });
}

Tokens analyzeSample(Reporter& r, const TextSearchService& service, std::string_view text) {
    r.operation("Analyzer::analyze(text)");
    r.input("text", quoted(text));
    Tokens tokens = service.analyzer().analyze(text);
    r.returns(formatTokens(tokens));
    return tokens;
}

// ============================================================================
// UC01 Startup and configuration
// ============================================================================

void uc01StartupAndConfiguration(Reporter& r) {
    const fs::path dir = "uc01";
    fs::create_directories(dir);

    r.step("Read a configuration file (comments, mixed-case keys, every option)");
    const std::string configText =
        "# Text-search service configuration used by UC01\n"
        "data_dir = data\n"
        "index_file = data/index.bin\n"
        "Ranking = TFIDF\n"
        "lowercase = true\n"
        "remove_stopwords = yes\n"
        "remove_punctuation = on\n"
        "stemming = false\n"
        "stopwords_file = ../stopwords_en.txt\n"
        "; semicolon comments are ignored as well\n"
        "stemwords_executable = stemwords\n"
        "stemmer_language = english\n";
    writeFile(dir / "textsearch.conf", configText);
    r.dumpText("file uc01/textsearch.conf", configText);
    r.operation("Config::fromFile(path)");
    r.input("path", "uc01/textsearch.conf");
    const Config config = Config::fromFile(dir / "textsearch.conf");
    r.dump("Config", config);
    r.check("keys are case-insensitive: config[\"RANKING\"] == \"TFIDF\"",
            config["RANKING"] == "TFIDF");
    r.check("relative data_dir is resolved against the config file's directory: uc01/data",
            config.getPath("data_dir", ".") == fs::path("uc01/data"));
    r.check("'yes' and 'on' are read as true",
            config.getBool("remove_stopwords", false) &&
                config.getBool("remove_punctuation", false));
    r.check("an absent key falls back to its default: getInt(\"port\", 50051) == 50051",
            config.getInt("port", 50051) == 50051);

    r.step("Turn the configuration into service settings");
    r.operation("ServiceSettings::fromConfig(config)");
    const ServiceSettings settings = ServiceSettings::fromConfig(config);
    r.returns("dataDirectory=" + settings.dataDirectory.generic_string() +
              ", indexFile=" + settings.indexFile.generic_string() +
              ", ranking=" + settings.ranking + "\nlowercase=" +
              std::to_string(settings.analyzer.lowercase) +
              ", removeStopWords=" + std::to_string(settings.analyzer.removeStopWords) +
              ", removePunctuation=" + std::to_string(settings.analyzer.removePunctuation) +
              ", stemming=" + std::to_string(settings.analyzer.stemming) +
              "\nstopWordsFile=" + settings.analyzer.stopWordsFile.generic_string() +
              ", stemwordsExecutable=" + settings.analyzer.stemwordsExecutable +
              ", stemmerLanguage=" + settings.analyzer.stemmerLanguage);
    r.check("index file resolves to uc01/data/index.bin",
            settings.indexFile == fs::path("uc01/data/index.bin"));
    r.check("stop-word list resolves to stopwords_en.txt",
            settings.analyzer.stopWordsFile == fs::path("stopwords_en.txt"));
    r.check("stemming is disabled", !settings.analyzer.stemming);

    r.step("Start the service from the configuration file (empty data directory)");
    r.operation("TextSearchService::fromConfigFile(configFile, log)");
    r.input("configFile", "uc01/textsearch.conf");
    const auto service = TextSearchService::fromConfigFile(dir / "textsearch.conf", r.serviceLog());
    r.showServiceLog();
    r.dump("TextSearchService", *service);
    r.check("ranking scheme is tfidf", service->scorer().name() == "tfidf");
    r.check("analyzer pipeline matches the configuration",
            service->analyzer().signature() == "whitespace|lowercase|stopwords(174)|punctuation");
    r.check("no documents are loaded", service->documents().size() == 0);
    r.check("an empty index file was written", fs::exists("uc01/data/index.bin"));

    r.step("Configuration file does not exist");
    r.operation("Config::fromFile(path)");
    r.input("path", "uc01/missing.conf");
    expectThrows<ConfigError>(r, "ConfigError", [&] { (void)Config::fromFile(dir / "missing.conf"); });

    r.step("Malformed line without '='");
    const std::string malformed = "ranking = tfidf\nthis line has no equals sign\n";
    writeFile(dir / "malformed.conf", malformed);
    r.dumpText("file uc01/malformed.conf", malformed);
    r.operation("Config::fromFile(path)");
    r.input("path", "uc01/malformed.conf");
    expectThrows<ConfigError>(r, "ConfigError",
                              [&] { (void)Config::fromFile(dir / "malformed.conf"); });

    r.step("Invalid boolean value");
    expectThrows<ConfigError>(r, "ConfigError",
                              [&] { (void)openService(r, dir / "badbool", {{"stemming", "maybe"}}); });

    r.step("Unknown ranking scheme");
    expectThrows<ConfigError>(r, "ConfigError",
                              [&] { (void)openService(r, dir / "badranking", {{"ranking", "bm25"}}); });

    r.step("Stop-word list file not found");
    expectThrows<ConfigError>(r, "ConfigError", [&] {
        (void)openService(r, dir / "nostopwords", {{"stopwords_file", "no-such-file.txt"}});
    });

    r.step("Stemming enabled but the stemwords executable cannot be run");
    expectThrows<StemmerError>(r, "StemmerError", [&] {
        (void)openService(r, dir / "nostemmer",
                          {{"stemming", "true"}, {"stemwords_executable", "/nonexistent/stemwords"}});
    });
}

// ============================================================================
// UC02 Upload and incremental indexing
// ============================================================================

void uc02UploadAndIndexing(Reporter& r) {
    const fs::path dir = "uc02";
    r.step("Start the service");
    const auto service = openService(r, dir);

    r.step("Upload the first document");
    const FixtureDocument& first = kFixtures[0];
    r.operation("TextSearchService::upload(title, text)");
    r.input("title", quoted(first.title));
    r.input("text", quoted(first.text));
    const DocId firstId = service->upload(std::string(first.title), std::string(first.text));
    r.returns(firstId);
    r.check("the first document gets identifier 1", firstId == 1);
    r.check("document persisted as uc02/data/documents/1.txt",
            fs::exists("uc02/data/documents/1.txt"));
    r.check("index persisted as uc02/data/index.bin", fs::exists("uc02/data/index.bin"));
    r.dump("InvertedIndex after 1 upload", service->index());

    r.step("Upload the remaining documents one at a time");
    Ids ids{firstId};
    std::vector<std::size_t> termCounts{service->index().termCount()};
    for (std::size_t i = 1; i < kFixtures.size(); ++i) {
        r.operation("TextSearchService::upload(title, text)");
        r.input("title", quoted(kFixtures[i].title));
        const DocId id =
            service->upload(std::string(kFixtures[i].title), std::string(kFixtures[i].text));
        r.returns(id);
        ids.push_back(id);
        termCounts.push_back(service->index().termCount());
    }
    r.note("dictionary size after each upload: " +
           join([&] {
               std::vector<std::string> parts;
               for (const std::size_t count : termCounts) {
                   parts.push_back(std::to_string(count));
               }
               return parts;
           }()));
    r.check("identifiers are unique and sequential: [1, 2, 3, 4, 5]", ids == Ids{1, 2, 3, 4, 5});
    r.check("the dictionary grows with every upload (incremental update)",
            std::is_sorted(termCounts.begin(), termCounts.end()) &&
                std::adjacent_find(termCounts.begin(), termCounts.end()) == termCounts.end());
    r.check("the index covers 5 documents", service->index().documentCount() == 5);
    r.dump("InvertedIndex after 5 uploads", service->index());
    r.dump("DocumentStore", service->documents());

    r.step("Inspect individual postings lists");
    const InvertedIndex& index = service->index();
    r.operation("InvertedIndex::operator[](term)");
    for (const std::string term : {"caesar", "rome", "brutus"}) {
        r.input("term", quoted(term));
        r.returns(index[term]);
    }
    r.check("caesar -> [1:5, 2:1, 3:2, 4:1, 5:1]",
            index["caesar"] == makePostings({{1, 5}, {2, 1}, {3, 2}, {4, 1}, {5, 1}}));
    r.check("rome -> [1:1, 2:4, 4:1]", index["rome"] == makePostings({{1, 1}, {2, 4}, {4, 1}}));
    r.check("brutus -> [3:3]", index["brutus"] == makePostings({{3, 3}}));
    bool allSorted = true;
    for (const auto& [term, list] : index.dictionary()) {
        allSorted = allSorted && std::is_sorted(list.begin(), list.end()) &&
                    std::adjacent_find(list.begin(), list.end()) == list.end();
    }
    r.check("every postings list is sorted by document id without duplicates", allSorted);

    r.step("Stop words and punctuation do not reach the dictionary");
    r.operation("InvertedIndex::postings(term)");
    r.input("terms", std::string("\"the\", \"and\", \"rome.\", \"caesar,\""));
    r.returns(std::string("all nullptr: ") +
              ((index.postings("the") == nullptr && index.postings("and") == nullptr &&
                index.postings("rome.") == nullptr && index.postings("caesar,") == nullptr)
                   ? "yes"
                   : "no"));
    r.check("stop words and punctuated forms are not indexed",
            index.postings("the") == nullptr && index.postings("and") == nullptr &&
                index.postings("rome.") == nullptr && index.postings("caesar,") == nullptr);

    r.step("Reject a document with an empty title");
    r.operation("TextSearchService::upload(title, text)");
    r.input("title", quoted(""));
    r.input("text", quoted("Some text."));
    expectThrows<InvalidArgumentError>(r, "InvalidArgumentError",
                                       [&] { (void)service->upload("", "Some text."); });

    r.step("Reject a document whose text is only whitespace");
    r.operation("TextSearchService::upload(title, text)");
    r.input("title", quoted("Blank"));
    r.input("text", quoted("   \n\t  "));
    expectThrows<InvalidArgumentError>(r, "InvalidArgumentError",
                                       [&] { (void)service->upload("Blank", "   \n\t  "); });
    r.check("rejected uploads stored nothing (5 documents, next id still 6)",
            service->documents().size() == 5 && service->documents().nextId() == 6);

    r.step("An upload that cannot be saved stores nothing");
    const auto uploadWhileBlocked = [&](const fs::path& blocked) {
        r.note("a directory at " + blocked.generic_string() + " blocks the write");
        fs::create_directory(blocked);
        r.operation("TextSearchService::upload(title, text)");
        r.input("title", quoted("Antony"));
        expectThrows<PersistenceError>(r, "PersistenceError",
                                       [&] { (void)service->upload("Antony", "Antony praised Caesar."); });
        fs::remove(blocked);
        r.check("still 5 documents in the store and in the index",
                service->documents().size() == 5 && index.documentCount() == 5 &&
                    index.postings("antony") == nullptr);
    };
    uploadWhileBlocked("uc02/data/index.bin.tmp");
    uploadWhileBlocked("uc02/data/documents/6.txt.tmp");

    r.step("Restart after the failed upload, then upload again");
    const auto restarted = openService(r, dir);
    r.check("the restarted service has 5 documents",
            restarted->documents().size() == 5 && restarted->index().documentCount() == 5);
    r.operation("TextSearchService::upload(title, text)");
    r.input("title", quoted("Antony"));
    const DocId retried = restarted->upload("Antony", "Antony praised Caesar.");
    r.returns(retried);
    r.check("the retry gets identifier 6 and is stored once",
            retried == 6 && restarted->documents().size() == 6 &&
                restarted->index()["antony"] == makePostings({{6, 1}}));
}

// ============================================================================
// UC03 Conjunctive search
// ============================================================================

void uc03ConjunctiveSearch(Reporter& r) {
    r.step("Start the service and upload the fixture documents");
    const auto service = openService(r, "uc03");
    uploadFixtures(r, *service);
    const InvertedIndex& index = service->index();

    r.step("Single keyword");
    auto results = runSearch(r, *service, makeQuery({"brutus"}));
    r.check("only document 3 contains 'brutus'", idsOf(results) == Ids{3});

    r.step("Two keywords combined with AND");
    results = runSearch(r, *service, makeQuery({"caesar", "brutus"}));
    r.check("only document 3 contains both 'caesar' and 'brutus'", idsOf(results) == Ids{3});

    results = runSearch(r, *service, makeQuery({"caesar", "rome"}));
    r.check("documents 1, 2 and 4 contain both 'caesar' and 'rome'",
            sortedIdsOf(results) == (Ids{1, 2, 4}));

    r.step("Postings intersection behind 'senate AND warned'");
    r.operation("PostingsList::operator&(other)");
    r.input("index[\"senate\"]", index["senate"]);
    r.input("index[\"warned\"]", index["warned"]);
    const PostingsList both = index["senate"] & index["warned"];
    r.returns(both);
    r.check("intersection is [4:2, 5:2] (common documents, summed tf)",
            both == makePostings({{4, 2}, {5, 2}}));
    results = runSearch(r, *service, makeQuery({"senate", "warned"}));
    r.check("search returns documents 4 and 5", sortedIdsOf(results) == (Ids{4, 5}));

    r.step("Several keywords in one string are split on whitespace");
    results = runSearch(r, *service, makeQuery({"senate warned"}));
    r.check("same documents as two separate keywords", sortedIdsOf(results) == (Ids{4, 5}));

    r.step("Keywords are normalised like documents (case and punctuation)");
    results = runSearch(r, *service, makeQuery({"CAESAR!", "Rome,"}));
    r.check("'CAESAR!' and 'Rome,' match like 'caesar' and 'rome'",
            sortedIdsOf(results) == (Ids{1, 2, 4}));

    r.step("Stop words inside a query are ignored");
    results = runSearch(r, *service, makeQuery({"the", "brutus"}));
    r.check("'the brutus' behaves like 'brutus'", idsOf(results) == Ids{3});

    r.step("Known terms with no document in common");
    results = runSearch(r, *service, makeQuery({"brutus", "rome"}));
    r.check("no document contains both 'brutus' and 'rome'", results.empty());

    r.step("Term that is not in the dictionary");
    results = runSearch(r, *service, makeQuery({"caesar", "cleopatra"}));
    r.check("unknown term 'cleopatra' gives no results", results.empty());

    r.step("Query made only of stop words and punctuation");
    searchExpectingError<InvalidQueryError>(r, *service, makeQuery({"the", "and", "!"}),
                                            "InvalidQueryError");

    r.step("Query without keywords");
    searchExpectingError<InvalidArgumentError>(r, *service, makeQuery({}), "InvalidArgumentError");
}

// ============================================================================
// UC04 Ranking
// ============================================================================

void uc04Ranking(Reporter& r) {
    const fs::path dir = "uc04";
    r.step("Start one service per ranking scheme on the same data");
    const auto overlap = openService(r, dir, {{"ranking", "overlap"}}, "overlap.conf");
    uploadFixtures(r, *overlap);
    const auto tfidf = openService(r, dir, {{"ranking", "tfidf"}}, "tfidf.conf");
    r.check("the second service loaded the saved index instead of rebuilding it",
            tfidf->index().documentCount() == 5);

    r.step("Term statistics for the query 'caesar rome'");
    const InvertedIndex& index = tfidf->index();
    const std::size_t n = tfidf->documents().liveCount();
    std::ostringstream table;
    table << "N = " << n << " live documents\n"
          << "term     df   idf = log10(N/df)\n";
    for (const std::string term : {"caesar", "rome"}) {
        const std::size_t df = index[term].documentFrequency();
        table << std::left << std::setw(9) << term << std::setw(5) << df
              << fixed4(TfIdfScorer::idf(df, n)) << '\n';
    }
    table << "doc  tf(caesar)  tf(rome)  overlap = tf+tf  tf-idf = sum tf*idf\n";
    for (const DocId id : {1U, 2U, 4U}) {
        const auto tfCaesar = index["caesar"].find(id)->termFrequency;
        const auto tfRome = index["rome"].find(id)->termFrequency;
        const double weighted =
            tfCaesar * TfIdfScorer::idf(index["caesar"].documentFrequency(), n) +
            tfRome * TfIdfScorer::idf(index["rome"].documentFrequency(), n);
        table << std::left << std::setw(5) << id << std::setw(12) << tfCaesar << std::setw(10)
              << tfRome << std::setw(17) << (tfCaesar + tfRome) << fixed4(weighted) << '\n';
    }
    r.dumpText("hand calculation from the postings lists", table.str());

    const double idfRome = std::log10(5.0 / 3.0);

    r.step("Unweighted overlap score: Score(q,d) = sum of tf(t,d)");
    auto results = runSearch(r, *overlap, makeQuery({"caesar", "rome"}));
    r.check("ranked order is [1, 2, 4]", idsOf(results) == (Ids{1, 2, 4}));
    r.check("scores are 6, 5, 2", results.size() == 3 && near(results[0].score, 6) &&
                                      near(results[1].score, 5) && near(results[2].score, 2));

    r.step("TF-IDF weighted overlap score: Score(q,d) = sum of tf(t,d) * log10(N/df(t))");
    results = runSearch(r, *tfidf, makeQuery({"caesar", "rome"}));
    r.check("ranked order is [2, 1, 4]", idsOf(results) == (Ids{2, 1, 4}));
    r.check("scores are 4*log10(5/3), log10(5/3), log10(5/3)",
            results.size() == 3 && near(results[0].score, 4 * idfRome) &&
                near(results[1].score, idfRome) && near(results[2].score, idfRome));
    r.note("'caesar' is in all 5 documents, so its idf is log10(5/5) = 0 and only 'rome' "
           "counts. Document 2 mentions Rome four times and moves to the top.");
    r.note("Documents 1 and 4 tie at 0.2218; ties are broken by ascending document id.");

    r.step("A term found in every document carries no weight under TF-IDF");
    results = runSearch(r, *tfidf, makeQuery({"caesar"}));
    r.check("all five documents score 0 and are listed by id",
            idsOf(results) == (Ids{1, 2, 3, 4, 5}) &&
                std::all_of(results.begin(), results.end(),
                            [](const SearchResult& result) { return near(result.score, 0); }));
    results = runSearch(r, *overlap, makeQuery({"caesar"}));
    r.check("overlap ranks by tf instead: [1, 3, 2, 4, 5]", idsOf(results) == (Ids{1, 3, 2, 4, 5}));

    r.step("Scorers used through the abstract Scorer interface");
    std::vector<std::unique_ptr<Scorer>> scorers;
    scorers.push_back(Scorer::create("overlap"));
    scorers.push_back(Scorer::create("tfidf"));
    const TermStatistics stats{4, 3, 5};
    std::vector<double> weights;
    for (const auto& scorer : scorers) {
        r.operation(scorer->name() + "->termWeight(stats)");
        r.input("stats", std::string("tf=4, df=3, N=5"));
        weights.push_back(scorer->termWeight(stats));
        r.returns(fixed4(weights.back()));
    }
    r.check("overlap weight is tf = 4", near(weights[0], 4));
    r.check("tf-idf weight is 4 * log10(5/3)", near(weights[1], 4 * idfRome));

    r.step("Unknown ranking scheme name");
    r.operation("Scorer::create(name)");
    r.input("name", quoted("bm25"));
    expectThrows<ConfigError>(r, "ConfigError", [] { (void)Scorer::create("bm25"); });
}

// ============================================================================
// UC05 Result limit
// ============================================================================

void uc05ResultLimit(Reporter& r) {
    r.step("Start the service (overlap ranking) and upload the fixture documents");
    const auto service = openService(r, "uc05", {{"ranking", "overlap"}});
    uploadFixtures(r, *service);

    r.step("No limit");
    auto results = runSearch(r, *service, makeQuery({"caesar"}));
    r.check("all 5 matches, ranked [1, 3, 2, 4, 5]", idsOf(results) == (Ids{1, 3, 2, 4, 5}));

    r.step("Limit of 1");
    results = runSearch(r, *service, makeQuery({"caesar"}, 1));
    r.check("only the best match, document 1", idsOf(results) == Ids{1});

    r.step("Limit of 3");
    results = runSearch(r, *service, makeQuery({"caesar"}, 3));
    r.check("the top 3 of the full ranking: [1, 3, 2]", idsOf(results) == (Ids{1, 3, 2}));

    r.step("Limit larger than the number of matches");
    results = runSearch(r, *service, makeQuery({"caesar"}, 10));
    r.check("all 5 matches", results.size() == 5);

    r.step("Limit of 0 is rejected");
    searchExpectingError<InvalidArgumentError>(r, *service, makeQuery({"caesar"}, 0),
                                               "InvalidArgumentError");
}

// ============================================================================
// UC06 Segments
// ============================================================================

void uc06Segments(Reporter& r) {
    r.step("Start the service and upload the fixture documents");
    const auto service = openService(r, "uc06");
    uploadFixtures(r, *service);

    r.step("Segments not requested");
    auto results = runSearch(r, *service, makeQuery({"senate"}));
    r.check("documents [1, 4, 5] without segments",
            idsOf(results) == (Ids{1, 4, 5}) &&
                std::all_of(results.begin(), results.end(),
                            [](const SearchResult& result) { return result.segments.empty(); }));

    r.step("Segments requested for one keyword");
    results = runSearch(r, *service, makeQuery({"senate"}, std::nullopt, true));
    r.check("document 4 returns the one sentence that mentions the Senate",
            results.size() == 3 &&
                results[1].segments == std::vector<std::string>{"The Senate of Rome met in the Curia."});

    r.step("Segments for two keywords: sentences containing one or more of them");
    results = runSearch(r, *service, makeQuery({"caesar", "warned"}, std::nullopt, true));
    r.check("documents [3, 4, 5] match", idsOf(results) == (Ids{3, 4, 5}));
    r.check("document 3: both sentences naming Caesar, not 'In the end, Brutus struck.'",
            results.size() == 3 &&
                results[0].segments ==
                    std::vector<std::string>{
                        "Brutus was a friend of Caesar.",
                        "Brutus joined the conspirators who warned that Caesar would rule as king."});
    r.check("document 5: one sentence per keyword",
            results.size() == 3 &&
                results[2].segments ==
                    std::vector<std::string>{
                        "Calpurnia dreamed that Caesar was in danger.",
                        "She warned him not to go to the Senate on the Ides of March."});

    r.step("A blank line ends a sentence");
    results = runSearch(r, *service, makeQuery({"historians"}, std::nullopt, true));
    r.check("the paragraph after the blank line is its own segment",
            results.size() == 1 &&
                results[0].segments == std::vector<std::string>{"Historians still argue about Caesar."});

    r.step("Segments combined with a result limit");
    results = runSearch(r, *service, makeQuery({"rome"}, 1, true));
    r.check("one result (document 2) with its 3 sentences about Rome",
            idsOf(results) == Ids{2} && results[0].segments.size() == 3);
}

// ============================================================================
// UC07 Full text
// ============================================================================

void uc07FullText(Reporter& r) {
    r.step("Start the service and upload the fixture documents");
    const auto service = openService(r, "uc07");
    uploadFixtures(r, *service);

    r.step("Retrieve an existing document");
    r.operation("TextSearchService::document(id)");
    r.input("id", 3);
    const Document& document = service->document(3);
    r.returns(document);
    r.dumpText("title", document.title());
    r.dumpText("text", document.text());
    r.check("title and text are exactly what was uploaded",
            document.title() == kFixtures[2].title && document.text() == kFixtures[2].text);

    r.step("Every document's text survives unchanged");
    bool allMatch = true;
    for (DocId id = 1; id <= kFixtures.size(); ++id) {
        const Document& d = service->document(id);
        allMatch = allMatch && d.title() == kFixtures[id - 1].title &&
                   d.text() == kFixtures[id - 1].text;
    }
    r.operation("TextSearchService::document(id) for id = 1..5");
    r.returns(std::string(allMatch ? "all 5 match the uploaded texts" : "MISMATCH"));
    r.check("all 5 documents are returned verbatim", allMatch);

    r.step("Unknown identifier");
    r.operation("TextSearchService::document(id)");
    r.input("id", 99);
    expectThrows<DocumentNotFoundError>(r, "DocumentNotFoundError",
                                        [&] { (void)service->document(99); });
    try {
        (void)service->document(99);
    } catch (const DocumentNotFoundError& e) {
        r.check("the exception carries the missing id (99)", e.id() == 99);
    }

    r.step("Identifier 0 is never assigned");
    r.operation("TextSearchService::document(id)");
    r.input("id", 0);
    expectThrows<DocumentNotFoundError>(r, "DocumentNotFoundError",
                                        [&] { (void)service->document(0); });
}

// ============================================================================
// UC08 Delete
// ============================================================================

void uc08Delete(Reporter& r) {
    r.step("Start the service and upload the fixture documents");
    const auto service = openService(r, "uc08");
    uploadFixtures(r, *service);
    auto results = runSearch(r, *service, makeQuery({"rome"}));
    r.check("before deletion 'rome' finds [2, 1, 4]", idsOf(results) == (Ids{2, 1, 4}));

    r.step("Delete document 2");
    r.operation("TextSearchService::remove(id)");
    r.input("id", 2);
    service->remove(2);
    r.returnsNothing();
    r.dump("DocumentStore", service->documents());
    r.dumpText("file uc08/data/documents/2.txt", readFile("uc08/data/documents/2.txt"));
    r.check("4 live documents remain", service->documents().liveCount() == 4);
    r.check("the deleted flag is persisted",
            contains(readFile("uc08/data/documents/2.txt"), "deleted: true"));

    r.step("Deleted documents are excluded from searches");
    results = runSearch(r, *service, makeQuery({"rome"}));
    r.check("'rome' now finds [1, 4]", idsOf(results) == (Ids{1, 4}));
    r.check("idf uses live counts only: N = 4, df = 2, score = log10(4/2)",
            results.size() == 2 && near(results[0].score, std::log10(2.0)) &&
                near(results[1].score, std::log10(2.0)));
    r.operation("InvertedIndex::operator[](term)");
    r.input("term", quoted("rome"));
    r.returns(service->index()["rome"]);
    r.check("the postings for document 2 stay in the index until a rebuild (soft delete)",
            service->index()["rome"].find(2) != nullptr);

    r.step("A deleted document cannot be retrieved");
    r.operation("TextSearchService::document(id)");
    r.input("id", 2);
    expectThrows<DocumentNotFoundError>(r, "DocumentNotFoundError",
                                        [&] { (void)service->document(2); });

    r.step("Deleting the same document again");
    r.operation("TextSearchService::remove(id)");
    r.input("id", 2);
    expectThrows<DocumentNotFoundError>(r, "DocumentNotFoundError", [&] { service->remove(2); });

    r.step("Deleting an identifier that was never assigned");
    r.operation("TextSearchService::remove(id)");
    r.input("id", 42);
    expectThrows<DocumentNotFoundError>(r, "DocumentNotFoundError", [&] { service->remove(42); });

    r.step("Identifiers of deleted documents are not reused");
    r.operation("TextSearchService::upload(title, text)");
    r.input("title", quoted("Rome Again"));
    r.input("text", quoted("Rome was not built in a day."));
    const DocId id = service->upload("Rome Again", "Rome was not built in a day.");
    r.returns(id);
    r.check("the new document gets id 6", id == 6);
}

// ============================================================================
// UC09 Persistence
// ============================================================================

void uc09Persistence(Reporter& r) {
    const fs::path dir = "uc09";
    std::map<std::string, PostingsList> savedDictionary;
    std::vector<Document> savedDocuments;
    std::vector<SearchResult> savedResults;
    {
        r.step("First run: upload the fixture documents and delete document 3");
        const auto service = openService(r, dir);
        uploadFixtures(r, *service);
        r.operation("TextSearchService::remove(id)");
        r.input("id", 3);
        service->remove(3);
        r.returnsNothing();
        savedResults = runSearch(r, *service, makeQuery({"caesar", "rome"}));
        savedDictionary = service->index().dictionary();
        for (const auto& [id, document] : service->documents().documents()) {
            savedDocuments.push_back(*document);
        }

        r.step("Files written to disk");
        r.dumpText("directory uc09/data", listDirectory("uc09/data"));
        r.dumpText("file uc09/data/documents/1.txt (text form)",
                   readFile("uc09/data/documents/1.txt"));
        r.dumpText("file uc09/data/documents/3.txt (deleted)",
                   readFile("uc09/data/documents/3.txt"));
        r.dumpText("file uc09/data/index.bin (binary form, first 96 bytes)",
                   hexDump(readFile("uc09/data/index.bin"), 96));
        r.check("one text file per document and a binary index file",
                fs::exists("uc09/data/index.bin") &&
                    std::distance(fs::directory_iterator("uc09/data/documents"),
                                  fs::directory_iterator{}) == 5);
        r.note("the service object is destroyed here (simulated shutdown)");
    }

    r.step("Second run: load the persisted documents and index at startup");
    const auto service = openService(r, dir);
    r.check("nothing was rebuilt: the saved index was reused",
            !contains(r.lastServiceLog(), "rebuil"));
    r.dump("InvertedIndex after restart", service->index());
    r.check("5 documents loaded, 4 of them live",
            service->documents().size() == 5 && service->documents().liveCount() == 4);
    r.check("the index loaded from disk equals the one saved",
            service->index().dictionary() == savedDictionary);
    bool documentsEqual = savedDocuments.size() == service->documents().size();
    for (const Document& saved : savedDocuments) {
        const Document* loaded = service->documents().find(saved.id());
        documentsEqual = documentsEqual && loaded != nullptr && *loaded == saved;
    }
    r.check("every document (id, title, text, deleted flag) equals the one saved", documentsEqual);

    r.step("Searches give the same results after the restart");
    const auto results = runSearch(r, *service, makeQuery({"caesar", "rome"}));
    bool sameResults = results.size() == savedResults.size();
    for (std::size_t i = 0; sameResults && i < results.size(); ++i) {
        sameResults = results[i].id == savedResults[i].id &&
                      near(results[i].score, savedResults[i].score);
    }
    r.check("same documents, order and scores as before the restart", sameResults);

    r.step("Deleted documents stay deleted after the restart");
    r.operation("TextSearchService::document(id)");
    r.input("id", 3);
    expectThrows<DocumentNotFoundError>(r, "DocumentNotFoundError",
                                        [&] { (void)service->document(3); });

    r.step("Identifiers continue after the restart");
    r.operation("TextSearchService::upload(title, text)");
    r.input("title", quoted("Cleopatra"));
    r.input("text", quoted("Cleopatra met Caesar in Alexandria."));
    const DocId id = service->upload("Cleopatra", "Cleopatra met Caesar in Alexandria.");
    r.returns(id);
    r.check("the next identifier is 6", id == 6);
}

// ============================================================================
// UC10 Rebuild
// ============================================================================

void uc10Rebuild(Reporter& r) {
    const fs::path dir = "uc10";
    const fs::path indexFile = "uc10/data/index.bin";
    {
        r.step("Setup: upload the fixture documents and delete document 2");
        const auto service = openService(r, dir);
        uploadFixtures(r, *service);
        r.operation("TextSearchService::remove(id)");
        r.input("id", 2);
        service->remove(2);
        r.returnsNothing();
        r.operation("InvertedIndex::operator[](term)");
        r.input("term", quoted("rome"));
        r.returns(service->index()["rome"]);
        r.note("the saved index still holds postings for deleted document 2");
    }

    {
        r.step("Index file deleted while the service is stopped");
        r.operation("std::filesystem::remove(path)");
        r.input("path", indexFile.generic_string());
        fs::remove(indexFile);
        r.returns(std::string(fs::exists(indexFile) ? "file still exists" : "file removed"));
        const auto service = openService(r, dir);
        r.check("the service noticed the missing file and rebuilt the index",
                contains(r.lastServiceLog(), "not found; rebuilding"));
        r.dump("InvertedIndex after rebuild", service->index());
        r.check("the index file was written again", fs::exists(indexFile));
        r.check("the rebuilt index covers only live documents [1, 3, 4, 5]",
                service->index().documents() == std::set<DocId>{1, 3, 4, 5});
        r.check("rome -> [1:1, 4:1] (deleted document 2 dropped)",
                service->index()["rome"] == makePostings({{1, 1}, {4, 1}}));
        const auto results = runSearch(r, *service, makeQuery({"rome"}));
        r.check("search results are unchanged: [1, 4]", idsOf(results) == (Ids{1, 4}));
    }

    {
        r.step("Restart with an intact index file: no rebuild");
        const auto service = openService(r, dir);
        r.check("index loaded from disk without a rebuild",
                contains(r.lastServiceLog(), "loaded index") &&
                    !contains(r.lastServiceLog(), "rebuil"));
        r.check("index covers 4 documents", service->index().documentCount() == 4);
    }

    {
        r.step("Index file corrupted (not an index file)");
        r.operation("overwrite index file");
        r.input("content", quoted("this is not an index"));
        writeFile(indexFile, "this is not an index");
        const auto service = openService(r, dir);
        r.check("the corrupt file was detected (bad magic number) and rebuilt",
                contains(r.lastServiceLog(), "bad magic number"));
        r.check("index rebuilt from the documents (4 documents)",
                service->index().documentCount() == 4);
        r.check("the index file is valid again",
                readFile(indexFile).starts_with("TSIX"));
    }

    {
        r.step("Index file truncated (incomplete write)");
        const std::string bytes = readFile(indexFile);
        r.operation("truncate index file");
        r.input("bytes kept", std::to_string(24) + " of " + std::to_string(bytes.size()));
        writeFile(indexFile, std::string_view(bytes).substr(0, 24));
        const auto service = openService(r, dir);
        r.check("the incomplete file was detected and rebuilt",
                contains(r.lastServiceLog(), "unexpected end of binary data"));
        r.check("index rebuilt from the documents (4 documents)",
                service->index().documentCount() == 4);
    }

    {
        r.step("Document file added while the service was stopped");
        const Document added(6, "Cleopatra", "Cleopatra met Caesar in Alexandria.\n");
        r.operation("Document::writeText(os)");
        r.input("document", added);
        r.input("path", std::string("uc10/data/documents/6.txt"));
        {
            std::ofstream out("uc10/data/documents/6.txt", std::ios::binary);
            added.writeText(out);
        }
        r.returnsNothing();
        const auto service = openService(r, dir);
        r.check("the new file was found and indexed without a full rebuild",
                contains(r.lastServiceLog(), "indexed 1 document(s) missing from the index") &&
                    !contains(r.lastServiceLog(), "rebuil"));
        r.check("the index now covers 5 documents",
                service->index().documentCount() == 5);
        const auto results = runSearch(r, *service, makeQuery({"cleopatra"}));
        r.check("the new document is searchable", idsOf(results) == Ids{6});
    }

    {
        r.step("Preprocessing configuration changed: stop words are now kept");
        const auto service = openService(r, dir, {{"remove_stopwords", "false"}});
        r.check("the old index was rejected because its preprocessing differs",
                contains(r.lastServiceLog(), "built with preprocessing"));
        r.check("the rebuilt index records the new pipeline",
                service->index().signature() == "whitespace|lowercase|punctuation");
        r.check("stop words are now in the dictionary: index[\"the\"] is not empty",
                !service->index()["the"].empty());

        r.step("Explicit rebuild on a running service");
        r.operation("TextSearchService::rebuildIndex()");
        const std::size_t termsBefore = service->index().termCount();
        service->rebuildIndex();
        r.returnsNothing();
        r.showServiceLog();
        r.check("the rebuilt index has the same terms and documents",
                service->index().termCount() == termsBefore &&
                    service->index().documentCount() == 5);
    }
}

// ============================================================================
// UC11 Preprocessing options
// ============================================================================

constexpr std::string_view kSample = "The Senate warned Caesar, but Caesar's RULING continued!";

void uc11Options(Reporter& r) {
    {
        r.step("Default pipeline: lowercase, stop words, punctuation, no stemming");
        const auto service = openService(r, "uc11/defaults");
        uploadFixtures(r, *service);
        r.dump("Analyzer", service->analyzer());
        const Tokens tokens = analyzeSample(r, *service, kSample);
        r.check("[senate, warned, caesar, caesars, ruling, continued]",
                tokens == Tokens{"senate", "warned", "caesar", "caesars", "ruling", "continued"});
        auto results = runSearch(r, *service, makeQuery({"rule"}));
        r.check("without stemming 'rule' only matches document 3", idsOf(results) == Ids{3});
        searchExpectingError<InvalidQueryError>(r, *service, makeQuery({"the"}),
                                                "InvalidQueryError");
    }

    {
        r.step("lowercase = false");
        const auto service = openService(r, "uc11/no-lowercase", {{"lowercase", "false"}});
        uploadFixtures(r, *service);
        r.dump("Analyzer", service->analyzer());
        const Tokens tokens = analyzeSample(r, *service, kSample);
        r.check("case is kept; capitalised 'The' is not in the lowercase stop list",
                tokens == Tokens{"The", "Senate", "warned", "Caesar", "Caesars", "RULING",
                                 "continued"});
        auto results = runSearch(r, *service, makeQuery({"rome"}));
        r.check("'rome' no longer matches 'Rome'", results.empty());
        results = runSearch(r, *service, makeQuery({"Rome"}));
        r.check("'Rome' matches documents 1, 2 and 4", sortedIdsOf(results) == (Ids{1, 2, 4}));
    }

    {
        r.step("remove_stopwords = false");
        const auto service = openService(r, "uc11/keep-stopwords", {{"remove_stopwords", "false"}});
        uploadFixtures(r, *service);
        r.dump("Analyzer", service->analyzer());
        const Tokens tokens = analyzeSample(r, *service, kSample);
        r.check("'the' and 'but' are kept",
                tokens == Tokens{"the", "senate", "warned", "caesar", "but", "caesars", "ruling",
                                 "continued"});
        const auto results = runSearch(r, *service, makeQuery({"the"}));
        r.check("'the' is now searchable and found in all 5 documents", results.size() == 5);
    }

    {
        r.step("remove_punctuation = false");
        const auto service =
            openService(r, "uc11/keep-punctuation", {{"remove_punctuation", "false"}});
        uploadFixtures(r, *service);
        r.dump("Analyzer", service->analyzer());
        const Tokens tokens = analyzeSample(r, *service, kSample);
        r.check("punctuation stays attached to the words",
                tokens ==
                    Tokens{"senate", "warned", "caesar,", "caesar's", "ruling", "continued!"});
        const auto results = runSearch(r, *service, makeQuery({"rome"}));
        r.check("'rome' misses 'Rome.' in document 1 and finds only [2, 4]",
                sortedIdsOf(results) == (Ids{2, 4}));
    }

    {
        r.step("stemming = true (Snowball stemwords utility)");
        r.operation("StemwordsStemmer::checkAvailable()");
        r.input("executable", quoted("stemwords"));
        bool available = true;
        try {
            StemwordsStemmer probe("stemwords", "english");
            probe.checkAvailable();
            r.returns(std::string("available"));
        } catch (const StemmerError& e) {
            r.exception(e);
            r.note("stemwords is not installed (sudo apt install libstemmer-tools); "
                   "the stemming checks are skipped");
            available = false;
        }
        if (available) {
            const auto service = openService(r, "uc11/stemming", {{"stemming", "true"}});
            uploadFixtures(r, *service);
            r.dump("Analyzer", service->analyzer());
            const Tokens tokens = analyzeSample(r, *service, kSample);
            r.check("[senat, warn, caesar, caesar, rule, continu]",
                    tokens == Tokens{"senat", "warn", "caesar", "caesar", "rule", "continu"});
            auto results = runSearch(r, *service, makeQuery({"rule"}));
            r.check("'rule' now also matches 'ruling': documents [3, 5]",
                    sortedIdsOf(results) == (Ids{3, 5}));
            results = runSearch(r, *service, makeQuery({"warning"}));
            r.check("'warning' matches 'warned' and 'warning': documents [3, 4, 5]",
                    sortedIdsOf(results) == (Ids{3, 4, 5}));
        }
    }

    r.note("the ranking option (overlap / tfidf) is exercised in UC04 and UC05");
}

} // namespace

const std::vector<UseCase>& useCases() {
    static const std::vector<UseCase> cases{
        {"UC01", "startup", "Startup and configuration",
         "read configuration options at startup, start on an empty data directory and reject "
         "invalid configurations.",
         &uc01StartupAndConfiguration},
        {"UC02", "upload", "Upload and incremental indexing",
         "assign unique identifiers to uploaded documents and update the inverted index "
         "after each upload.",
         &uc02UploadAndIndexing},
        {"UC03", "search", "Conjunctive (AND) keyword search",
         "return only documents that contain every query keyword after preprocessing.",
         &uc03ConjunctiveSearch},
        {"UC04", "ranking", "Ranking: unweighted overlap and TF-IDF",
         "rank matches with both scoring schemes and compare them with a hand calculation.",
         &uc04Ranking},
        {"UC05", "limit", "Limiting the number of results",
         "optionally return only the best N documents.", &uc05ResultLimit},
        {"UC06", "segments", "Returning matching text segments",
         "optionally return the sentences that contain one or more query keywords.",
         &uc06Segments},
        {"UC07", "get", "Retrieving the full text of a document",
         "return a document's title and text by identifier.", &uc07FullText},
        {"UC08", "delete", "Deleting documents",
         "mark documents as deleted and exclude them from searches and retrieval.",
         &uc08Delete},
        {"UC09", "persistence", "Persistence and loading at startup",
         "store documents as text and the index in binary form, and load both at startup.",
         &uc09Persistence},
        {"UC10", "rebuild", "Rebuilding the inverted index",
         "rebuild the index when its file is deleted, corrupt, incomplete or built with "
         "other settings.",
         &uc10Rebuild},
        {"UC11", "options", "Linguistic preprocessing options",
         "show the effect of each configurable preprocessing step on indexing and search.",
         &uc11Options},
    };
    return cases;
}

} // namespace driver
