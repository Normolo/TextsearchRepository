#pragma once

#include "textsearch/Interfaces.hpp"
#include "textsearch/Types.hpp"

#include <compare>
#include <cstdint>
#include <vector>

namespace textsearch {

/// One entry of a postings list: a document containing the term and the
/// number of times the term occurs in it (tf_{t,d}).
struct Posting {
    DocId docId = 0;
    std::uint32_t termFrequency = 0;

    // Postings are identified and ordered by document id only.
    friend bool operator==(const Posting& a, const Posting& b) noexcept {
        return a.docId == b.docId;
    }
    friend std::strong_ordering operator<=>(const Posting& a, const Posting& b) noexcept {
        return a.docId <=> b.docId;
    }
};

std::ostream& operator<<(std::ostream& os, const Posting& posting);

/// The postings list of one term, kept sorted by document id as described
/// in Manning et al., Section 1.2. Its length is the document frequency df_t.
class PostingsList final : public Printable, public BinarySerializable {
public:
    PostingsList() = default;
    explicit PostingsList(std::vector<Posting> postings); // must be sorted, unique

    /// Records `termFrequency` occurrences of the term in `docId`.
    void add(DocId docId, std::uint32_t termFrequency);

    [[nodiscard]] std::size_t documentFrequency() const noexcept { return postings_.size(); }
    [[nodiscard]] bool empty() const noexcept { return postings_.empty(); }
    [[nodiscard]] const std::vector<Posting>& postings() const noexcept { return postings_; }
    [[nodiscard]] auto begin() const noexcept { return postings_.begin(); }
    [[nodiscard]] auto end() const noexcept { return postings_.end(); }

    /// Binary search for a document; nullptr if the term does not occur in it.
    [[nodiscard]] const Posting* find(DocId docId) const noexcept;

    /// Intersection (Manning et al., Figure 1.6): walks both sorted lists in
    /// a single linear merge. The resulting postings carry the summed term
    /// frequencies of both operands, so chaining `a & b & c` yields each
    /// common document's combined term frequency.
    [[nodiscard]] PostingsList operator&(const PostingsList& other) const;
    PostingsList& operator&=(const PostingsList& other);

    /// Equal when both lists hold the same documents with the same frequencies.
    bool operator==(const PostingsList& other) const noexcept;

    void print(std::ostream& os) const override;
    void writeBinary(std::ostream& os) const override;
    void readBinary(std::istream& is) override;

private:
    std::vector<Posting> postings_;
};

} // namespace textsearch
