#pragma once

#include "textsearch/Types.hpp"

#include <string>
#include <unordered_map>

namespace textsearch {

/// Reduces words to their stems. Abstract so that the external utility can
/// be swapped (e.g. for an in-process libstemmer binding) without touching
/// the analyzer.
class Stemmer {
public:
    virtual ~Stemmer() = default;

    /// Stems every word, preserving order and count.
    [[nodiscard]] virtual Tokens stem(Tokens words) = 0;
    [[nodiscard]] virtual std::string name() const = 0;

protected:
    Stemmer() = default;
    Stemmer(const Stemmer&) = default;
    Stemmer& operator=(const Stemmer&) = default;
};

/// Runs the Snowball `stemwords` utility (Debian package libstemmer-tools).
/// Words are sent to it in batches (one process per batch, not per word)
/// and results are cached, since the same words recur constantly.
class StemwordsStemmer final : public Stemmer {
public:
    StemwordsStemmer(std::string executable, std::string language);

    [[nodiscard]] Tokens stem(Tokens words) override;
    [[nodiscard]] std::string name() const override;

    /// Runs the utility once on a sample word; throws StemmerError if it is
    /// unavailable, so misconfiguration is reported at startup.
    void checkAvailable();

    [[nodiscard]] std::size_t cacheSize() const noexcept { return cache_.size(); }

private:
    [[nodiscard]] Tokens runStemwords(const Tokens& words) const;

    std::string executable_;
    std::string language_;
    std::unordered_map<std::string, std::string> cache_;
};

} // namespace textsearch
