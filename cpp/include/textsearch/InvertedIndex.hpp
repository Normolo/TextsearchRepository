#pragma once

#include "textsearch/Interfaces.hpp"
#include "textsearch/PostingsList.hpp"
#include "textsearch/Types.hpp"

#include <filesystem>
#include <map>
#include <set>
#include <string>
#include <utility>

namespace textsearch {

/// In-memory inverted index (Manning et al., Section 1.2): a dictionary of
/// terms, each pointing to its postings list. The dictionary is a sorted
/// std::map so dumps and the binary file list terms alphabetically.
///
/// Multiple inheritance: an index is both Printable (dumps) and
/// BinarySerializable (persistence).
class InvertedIndex final : public Printable, public BinarySerializable {
public:
    InvertedIndex() = default;

    /// Adds a document's (already preprocessed) terms. Each distinct term
    /// gets one posting carrying its frequency in the document.
    /// Throws InvalidArgumentError if the document was already indexed.
    void addDocument(DocId docId, const Tokens& terms);

    [[nodiscard]] bool containsDocument(DocId docId) const noexcept {
        return documents_.contains(docId);
    }

    /// Postings list of `term`, or nullptr if the term is not in the dictionary.
    [[nodiscard]] const PostingsList* postings(const std::string& term) const noexcept;

    /// Postings list of `term`; an empty list if the term is unknown.
    const PostingsList& operator[](const std::string& term) const noexcept;

    [[nodiscard]] std::size_t termCount() const noexcept { return dictionary_.size(); }
    [[nodiscard]] std::size_t documentCount() const noexcept { return documents_.size(); }
    [[nodiscard]] std::size_t postingCount() const noexcept;
    [[nodiscard]] const std::set<DocId>& documents() const noexcept { return documents_; }
    [[nodiscard]] const std::map<std::string, PostingsList>& dictionary() const noexcept {
        return dictionary_;
    }

    void clear() noexcept;

    /// Signature of the linguistic preprocessing the index was built with.
    /// Stored in the index file so a configuration change forces a rebuild.
    [[nodiscard]] const std::string& signature() const noexcept { return signature_; }
    void setSignature(std::string signature) { signature_ = std::move(signature); }

    void print(std::ostream& os) const override;
    void writeBinary(std::ostream& os) const override;
    void readBinary(std::istream& is) override;

    /// Atomically writes the index file (temporary file + rename).
    void saveToFile(const std::filesystem::path& path) const;

    /// Reads an index file. Throws PersistenceError if it is missing or
    /// corrupt, IndexMismatchError if it was built with another signature.
    [[nodiscard]] static InvertedIndex loadFromFile(const std::filesystem::path& path,
                                                    const std::string& expectedSignature);

private:
    std::map<std::string, PostingsList> dictionary_;
    std::set<DocId> documents_;
    std::string signature_;
};

} // namespace textsearch
