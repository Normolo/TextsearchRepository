#include "textsearch/TokenFilter.hpp"

#include "textsearch/Exceptions.hpp"
#include "textsearch/Stemmer.hpp"
#include "textsearch/TextUtils.hpp"

#include <algorithm>
#include <fstream>
#include <utility>

namespace textsearch {

// ---- TokenFilter -----------------------------------------------------------

TokenBatch TokenFilter::apply(TokenBatch batch) const {
    for (Tokens& tokens : batch) {
        std::erase_if(tokens, [this](std::string& token) { return !transform(token); });
    }
    return batch;
}

bool TokenFilter::transform(std::string& /*token*/) const {
    return true;
}

// ---- LowercaseFilter -------------------------------------------------------

bool LowercaseFilter::transform(std::string& token) const {
    token = text::toLower(std::move(token));
    return true;
}

// ---- PunctuationFilter -----------------------------------------------------

bool PunctuationFilter::transform(std::string& token) const {
    std::erase_if(token, text::isPunctuation);
    return !token.empty();
}

// ---- StopWordFilter --------------------------------------------------------

StopWordFilter::StopWordFilter(std::unordered_set<std::string> stopWords)
    : stopWords_(std::move(stopWords)) {}

std::unordered_set<std::string> StopWordFilter::loadSnowballList(
    const std::filesystem::path& path) {
    std::ifstream in(path);
    if (!in) {
        throw ConfigError("cannot open stop-word file '" + path.string() + "'");
    }
    std::unordered_set<std::string> words;
    std::string line;
    while (std::getline(in, line)) {
        const auto bar = line.find('|');
        const Tokens fields = text::tokenize(line.substr(0, bar));
        if (!fields.empty()) {
            words.insert(fields.front());
        }
    }
    return words;
}

std::string StopWordFilter::name() const {
    return "stopwords(" + std::to_string(stopWords_.size()) + ")";
}

bool StopWordFilter::isStopWord(const std::string& token) const {
    return stopWords_.contains(token) || stopWords_.contains(text::trimPunctuation(token));
}

bool StopWordFilter::transform(std::string& token) const {
    return !isStopWord(token);
}

// ---- StemFilter ------------------------------------------------------------

StemFilter::StemFilter(std::shared_ptr<Stemmer> stemmer) : stemmer_(std::move(stemmer)) {
    if (!stemmer_) {
        throw InvalidArgumentError("StemFilter requires a stemmer");
    }
}

std::string StemFilter::name() const {
    return "stem:" + stemmer_->name();
}

TokenBatch StemFilter::apply(TokenBatch batch) const {
    // Flatten the whole batch so the stemmer is invoked once, then scatter
    // the stems back into their original lists.
    Tokens flat;
    for (Tokens& tokens : batch) {
        std::move(tokens.begin(), tokens.end(), std::back_inserter(flat));
    }
    Tokens stems = stemmer_->stem(std::move(flat));
    auto next = stems.begin();
    for (Tokens& tokens : batch) {
        for (std::string& token : tokens) {
            token = std::move(*next++);
        }
    }
    return batch;
}

} // namespace textsearch
