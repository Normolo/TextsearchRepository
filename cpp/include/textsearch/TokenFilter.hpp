#pragma once

#include "textsearch/Types.hpp"

#include <filesystem>
#include <memory>
#include <string>
#include <unordered_set>

namespace textsearch {

class Stemmer;

/// One step of the linguistic preprocessing pipeline (Manning et al.,
/// Section 2.2). Concrete filters normally only override transform(); the
/// default apply() runs it on every token and drops rejected ones. Filters
/// that need the whole batch (stemming) override apply() instead.
///
/// apply() takes the batch by value and returns it, so the pipeline moves
/// the same token buffers from filter to filter without copying.
class TokenFilter {
public:
    virtual ~TokenFilter() = default;

    [[nodiscard]] virtual std::string name() const = 0;
    [[nodiscard]] virtual TokenBatch apply(TokenBatch batch) const;

protected:
    TokenFilter() = default;
    TokenFilter(const TokenFilter&) = default;
    TokenFilter& operator=(const TokenFilter&) = default;

    /// Transforms a token in place; returns false to drop it.
    virtual bool transform(std::string& token) const;
};

/// Case folding: converts tokens to lowercase.
class LowercaseFilter final : public TokenFilter {
public:
    [[nodiscard]] std::string name() const override { return "lowercase"; }

protected:
    bool transform(std::string& token) const override;
};

/// Removes punctuation characters; tokens that become empty are dropped.
class PunctuationFilter final : public TokenFilter {
public:
    [[nodiscard]] std::string name() const override { return "punctuation"; }

protected:
    bool transform(std::string& token) const override;
};

/// Drops stop words. Runs before punctuation removal so contractions in the
/// stop list ("isn't") still match; surrounding punctuation is ignored when
/// comparing ("(the," is a stop word).
class StopWordFilter final : public TokenFilter {
public:
    explicit StopWordFilter(std::unordered_set<std::string> stopWords);

    /// Parses a Snowball-format list: one word per line, '|' starts a comment.
    [[nodiscard]] static std::unordered_set<std::string> loadSnowballList(
        const std::filesystem::path& path);

    [[nodiscard]] std::string name() const override;
    [[nodiscard]] bool isStopWord(const std::string& token) const;
    [[nodiscard]] std::size_t size() const noexcept { return stopWords_.size(); }

protected:
    bool transform(std::string& token) const override;

private:
    std::unordered_set<std::string> stopWords_;
};

/// Replaces each token by its stem using a (shared) Stemmer.
class StemFilter final : public TokenFilter {
public:
    explicit StemFilter(std::shared_ptr<Stemmer> stemmer);

    [[nodiscard]] std::string name() const override;
    [[nodiscard]] TokenBatch apply(TokenBatch batch) const override;

private:
    std::shared_ptr<Stemmer> stemmer_;
};

} // namespace textsearch
