#include "textsearch/InvertedIndex.hpp"

#include "textsearch/BinaryIO.hpp"
#include "textsearch/Exceptions.hpp"

#include <array>
#include <fstream>
#include <ostream>
#include <system_error>
#include <unordered_map>
#include <utility>

namespace fs = std::filesystem;

namespace textsearch {

namespace {

constexpr std::array<char, 4> kMagic{'T', 'S', 'I', 'X'};
constexpr std::uint32_t kFormatVersion = 1;

} // namespace

void InvertedIndex::addDocument(DocId docId, const Tokens& terms) {
    if (documents_.contains(docId)) {
        throw InvalidArgumentError("document " + std::to_string(docId) + " is already indexed");
    }
    // Count term frequencies first ("sort and group" step of Section 1.2),
    // then add exactly one posting per distinct term.
    std::unordered_map<std::string, std::uint32_t> frequencies;
    for (const std::string& term : terms) {
        ++frequencies[term];
    }
    for (const auto& [term, frequency] : frequencies) {
        dictionary_[term].add(docId, frequency);
    }
    documents_.insert(docId);
}

const PostingsList* InvertedIndex::postings(const std::string& term) const noexcept {
    const auto it = dictionary_.find(term);
    return it == dictionary_.end() ? nullptr : &it->second;
}

const PostingsList& InvertedIndex::operator[](const std::string& term) const noexcept {
    static const PostingsList empty;
    const PostingsList* list = postings(term);
    return list != nullptr ? *list : empty;
}

std::size_t InvertedIndex::postingCount() const noexcept {
    std::size_t total = 0;
    for (const auto& [term, list] : dictionary_) {
        total += list.documentFrequency();
    }
    return total;
}

void InvertedIndex::clear() noexcept {
    dictionary_.clear();
    documents_.clear();
}

void InvertedIndex::print(std::ostream& os) const {
    os << "InvertedIndex: " << dictionary_.size() << " term(s), " << documents_.size()
       << " indexed document(s), " << postingCount() << " posting(s)\n"
       << "  signature: " << signature_ << '\n';
    for (const auto& [term, list] : dictionary_) {
        os << "  " << term << " -> " << list << '\n';
    }
}

void InvertedIndex::writeBinary(std::ostream& os) const {
    os.write(kMagic.data(), kMagic.size());
    binio::write<std::uint32_t>(os, kFormatVersion);
    binio::writeString(os, signature_);
    binio::write<std::uint64_t>(os, documents_.size());
    for (const DocId id : documents_) {
        binio::write<std::uint32_t>(os, id);
    }
    binio::write<std::uint64_t>(os, dictionary_.size());
    for (const auto& [term, list] : dictionary_) {
        binio::writeString(os, term);
        list.writeBinary(os);
    }
}

void InvertedIndex::readBinary(std::istream& is) {
    std::array<char, 4> magic{};
    is.read(magic.data(), magic.size());
    if (!is || magic != kMagic) {
        throw PersistenceError("not an index file (bad magic number)");
    }
    const auto version = binio::read<std::uint32_t>(is);
    if (version != kFormatVersion) {
        throw PersistenceError("unsupported index format version " + std::to_string(version));
    }

    // Build into locals and swap in at the end (strong exception guarantee).
    std::string signature = binio::readString(is);
    std::set<DocId> documents;
    const auto documentCount = binio::read<std::uint64_t>(is);
    for (std::uint64_t i = 0; i < documentCount; ++i) {
        documents.insert(binio::read<std::uint32_t>(is));
    }
    std::map<std::string, PostingsList> dictionary;
    const auto termCount = binio::read<std::uint64_t>(is);
    for (std::uint64_t i = 0; i < termCount; ++i) {
        std::string term = binio::readString(is);
        PostingsList list;
        list.readBinary(is);
        dictionary.emplace_hint(dictionary.end(), std::move(term), std::move(list));
    }
    if (is.peek() != std::char_traits<char>::eof()) {
        throw PersistenceError("corrupt index: trailing data");
    }

    signature_ = std::move(signature);
    documents_ = std::move(documents);
    dictionary_ = std::move(dictionary);
}

void InvertedIndex::saveToFile(const fs::path& path) const {
    if (path.has_parent_path()) {
        fs::create_directories(path.parent_path());
    }
    const fs::path temporary = fs::path(path).concat(".tmp");
    {
        std::ofstream out(temporary, std::ios::binary | std::ios::trunc);
        if (!out) {
            throw PersistenceError("cannot write index file '" + temporary.string() + "'");
        }
        writeBinary(out);
        out.flush();
        if (!out) {
            throw PersistenceError("failed writing index file '" + temporary.string() + "'");
        }
    }
    std::error_code ec;
    fs::rename(temporary, path, ec);
    if (ec) {
        throw PersistenceError("cannot rename '" + temporary.string() + "': " + ec.message());
    }
}

InvertedIndex InvertedIndex::loadFromFile(const fs::path& path,
                                          const std::string& expectedSignature) {
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        throw PersistenceError("cannot open index file '" + path.string() + "'");
    }
    InvertedIndex index;
    index.readBinary(in);
    if (index.signature_ != expectedSignature) {
        throw IndexMismatchError("index was built with preprocessing '" + index.signature_ +
                                 "' but the configuration requires '" + expectedSignature + "'");
    }
    return index; // moved out (NRVO)
}

} // namespace textsearch
