#include "textsearch/PostingsList.hpp"

#include "textsearch/BinaryIO.hpp"
#include "textsearch/Exceptions.hpp"

#include <algorithm>
#include <ostream>
#include <utility>

namespace textsearch {

std::ostream& operator<<(std::ostream& os, const Posting& posting) {
    return os << posting.docId << ':' << posting.termFrequency;
}

PostingsList::PostingsList(std::vector<Posting> postings) : postings_(std::move(postings)) {}

void PostingsList::add(DocId docId, std::uint32_t termFrequency) {
    // Documents receive increasing ids, so the common case is an append.
    if (postings_.empty() || postings_.back().docId < docId) {
        postings_.push_back({docId, termFrequency});
        return;
    }
    const Posting probe{docId, 0};
    const auto it = std::lower_bound(postings_.begin(), postings_.end(), probe);
    if (it != postings_.end() && it->docId == docId) {
        it->termFrequency += termFrequency;
    } else {
        postings_.insert(it, {docId, termFrequency});
    }
}

const Posting* PostingsList::find(DocId docId) const noexcept {
    const Posting probe{docId, 0};
    const auto it = std::lower_bound(postings_.begin(), postings_.end(), probe);
    return (it != postings_.end() && it->docId == docId) ? &*it : nullptr;
}

PostingsList PostingsList::operator&(const PostingsList& other) const {
    std::vector<Posting> answer;
    answer.reserve(std::min(postings_.size(), other.postings_.size()));
    auto p1 = postings_.begin();
    auto p2 = other.postings_.begin();
    while (p1 != postings_.end() && p2 != other.postings_.end()) {
        if (p1->docId == p2->docId) {
            answer.push_back({p1->docId, p1->termFrequency + p2->termFrequency});
            ++p1;
            ++p2;
        } else if (p1->docId < p2->docId) {
            ++p1;
        } else {
            ++p2;
        }
    }
    return PostingsList(std::move(answer)); // vector moved in, result moved/elided out
}

bool PostingsList::operator==(const PostingsList& other) const noexcept {
    return std::equal(postings_.begin(), postings_.end(), other.postings_.begin(),
                      other.postings_.end(), [](const Posting& a, const Posting& b) {
                          return a.docId == b.docId && a.termFrequency == b.termFrequency;
                      });
}

PostingsList& PostingsList::operator&=(const PostingsList& other) {
    *this = *this & other; // move-assigns the temporary
    return *this;
}

void PostingsList::print(std::ostream& os) const {
    os << "df=" << postings_.size() << " [";
    for (std::size_t i = 0; i < postings_.size(); ++i) {
        os << (i == 0 ? "" : ", ") << postings_[i];
    }
    os << ']';
}

void PostingsList::writeBinary(std::ostream& os) const {
    binio::write<std::uint64_t>(os, postings_.size());
    for (const Posting& posting : postings_) {
        binio::write<std::uint32_t>(os, posting.docId);
        binio::write<std::uint32_t>(os, posting.termFrequency);
    }
}

void PostingsList::readBinary(std::istream& is) {
    const auto count = binio::read<std::uint64_t>(is);
    std::vector<Posting> postings;
    for (std::uint64_t i = 0; i < count; ++i) {
        Posting posting;
        posting.docId = binio::read<std::uint32_t>(is);
        posting.termFrequency = binio::read<std::uint32_t>(is);
        if (!postings.empty() && postings.back().docId >= posting.docId) {
            throw PersistenceError("corrupt index: postings not sorted by document id");
        }
        postings.push_back(posting);
    }
    postings_ = std::move(postings);
}

} // namespace textsearch
