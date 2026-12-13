#include "textsearch/Document.hpp"

#include "textsearch/Exceptions.hpp"
#include "textsearch/TextUtils.hpp"

#include <algorithm>
#include <istream>
#include <iterator>
#include <ostream>
#include <utility>

namespace textsearch {

namespace {

constexpr std::string_view kSeparator = "---";

/// Titles live on a single header line, so line breaks are flattened.
std::string sanitiseTitle(std::string title) {
    std::replace_if(title.begin(), title.end(), [](char c) { return c == '\n' || c == '\r'; }, ' ');
    return text::trim(title);
}

std::string headerValue(const std::string& line, std::string_view key) {
    const std::string prefix = std::string(key) + ":";
    if (line.rfind(prefix, 0) != 0) {
        throw PersistenceError("malformed document header: expected '" + prefix + "' but got '" +
                               line + "'");
    }
    return text::trim(line.substr(prefix.size()));
}

} // namespace

Document::Document(DocId id, std::string title, std::string text)
    : id_(id), title_(sanitiseTitle(std::move(title))), text_(std::move(text)) {}

void Document::print(std::ostream& os) const {
    os << "Document #" << id_ << " \"" << title_ << "\" (" << text_.size() << " bytes"
       << (deleted_ ? ", DELETED" : "") << ")";
}

void Document::writeText(std::ostream& os) const {
    os << "id: " << id_ << '\n'
       << "title: " << title_ << '\n'
       << "deleted: " << (deleted_ ? "true" : "false") << '\n'
       << kSeparator << '\n'
       << text_;
    if (!os) {
        throw PersistenceError("failed to write document " + std::to_string(id_));
    }
}

void Document::readText(std::istream& is) {
    std::string line;
    auto nextLine = [&]() -> std::string {
        if (!std::getline(is, line)) {
            throw PersistenceError("truncated document header");
        }
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        return line;
    };

    const std::string idValue = headerValue(nextLine(), "id");
    DocId id = 0;
    try {
        id = static_cast<DocId>(std::stoul(idValue));
    } catch (const std::logic_error&) {
        throw PersistenceError("malformed document id '" + idValue + "'");
    }
    std::string title = headerValue(nextLine(), "title");
    const std::string deleted = headerValue(nextLine(), "deleted");
    if (deleted != "true" && deleted != "false") {
        throw PersistenceError("malformed deleted flag '" + deleted + "'");
    }
    if (nextLine() != kSeparator) {
        throw PersistenceError("missing '---' separator after document header");
    }
    std::string body{std::istreambuf_iterator<char>(is), std::istreambuf_iterator<char>()};

    // Only commit once everything parsed (strong exception guarantee).
    id_ = id;
    title_ = std::move(title);
    deleted_ = deleted == "true";
    text_ = std::move(body);
}

bool Document::operator==(const Document& other) const {
    return id_ == other.id_ && title_ == other.title_ && text_ == other.text_ &&
           deleted_ == other.deleted_;
}

} // namespace textsearch
