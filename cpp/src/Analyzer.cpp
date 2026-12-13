#include "textsearch/Analyzer.hpp"

#include "textsearch/Config.hpp"
#include "textsearch/Exceptions.hpp"
#include "textsearch/Stemmer.hpp"
#include "textsearch/TextUtils.hpp"

#include <ostream>
#include <utility>

namespace textsearch {

AnalyzerSettings AnalyzerSettings::fromConfig(const Config& config) {
    AnalyzerSettings settings;
    settings.lowercase = config.getBool("lowercase", settings.lowercase);
    settings.removeStopWords = config.getBool("remove_stopwords", settings.removeStopWords);
    settings.removePunctuation = config.getBool("remove_punctuation", settings.removePunctuation);
    settings.stemming = config.getBool("stemming", settings.stemming);
    settings.stopWordsFile = config.getPath("stopwords_file", settings.stopWordsFile);
    settings.stemwordsExecutable =
        config.getString("stemwords_executable", settings.stemwordsExecutable);
    settings.stemmerLanguage = config.getString("stemmer_language", settings.stemmerLanguage);
    return settings;
}

std::unique_ptr<Analyzer> Analyzer::create(const AnalyzerSettings& settings) {
    auto analyzer = std::make_unique<Analyzer>();
    if (settings.lowercase) {
        analyzer->addFilter(std::make_unique<LowercaseFilter>());
    }
    if (settings.removeStopWords) {
        analyzer->addFilter(std::make_unique<StopWordFilter>(
            StopWordFilter::loadSnowballList(settings.stopWordsFile)));
    }
    if (settings.removePunctuation) {
        analyzer->addFilter(std::make_unique<PunctuationFilter>());
    }
    if (settings.stemming) {
        auto stemmer = std::make_shared<StemwordsStemmer>(settings.stemwordsExecutable,
                                                          settings.stemmerLanguage);
        stemmer->checkAvailable(); // fail fast at startup
        analyzer->addFilter(std::make_unique<StemFilter>(std::move(stemmer)));
    }
    return analyzer;
}

Analyzer& Analyzer::addFilter(std::unique_ptr<TokenFilter> filter) {
    if (!filter) {
        throw InvalidArgumentError("cannot add a null filter to the analyzer");
    }
    filters_.push_back(std::move(filter));
    return *this;
}

Tokens Analyzer::analyze(std::string_view text) const {
    TokenBatch batch = analyzeAll({text});
    return std::move(batch.front());
}

TokenBatch Analyzer::analyzeAll(const std::vector<std::string_view>& texts) const {
    TokenBatch batch;
    batch.reserve(texts.size());
    for (const std::string_view text : texts) {
        batch.push_back(text::tokenize(text::normaliseTypography(text)));
    }
    for (const auto& filter : filters_) {
        batch = filter->apply(std::move(batch)); // dynamic dispatch on each filter
    }
    return batch;
}

std::string Analyzer::signature() const {
    std::string signature = "whitespace";
    for (const auto& filter : filters_) {
        signature += "|" + filter->name();
    }
    return signature;
}

void Analyzer::print(std::ostream& os) const {
    os << "Analyzer pipeline: tokenize(whitespace)";
    for (const auto& filter : filters_) {
        os << " -> " << filter->name();
    }
}

} // namespace textsearch
