#pragma once

#include "textsearch/Interfaces.hpp"
#include "textsearch/Types.hpp"

#include <string>

namespace textsearch {

/// An uploaded text document. Deletion is logical: the document is kept
/// (on disk and in memory) but flagged so it is excluded from searches and
/// retrieval, and its identifier is never reused.
///
/// Inherits from two interfaces (multiple inheritance): it can be printed
/// and persisted in text form.
class Document final : public Printable, public TextSerializable {
public:
    Document() = default;
    Document(DocId id, std::string title, std::string text);

    // Documents can be large, so moving (stealing the strings' buffers)
    // matters; copies are still allowed for value semantics.
    Document(const Document&) = default;
    Document& operator=(const Document&) = default;
    Document(Document&&) noexcept = default;
    Document& operator=(Document&&) noexcept = default;
    ~Document() override = default;

    [[nodiscard]] DocId id() const noexcept { return id_; }
    [[nodiscard]] const std::string& title() const noexcept { return title_; }
    [[nodiscard]] const std::string& text() const noexcept { return text_; }
    [[nodiscard]] bool isDeleted() const noexcept { return deleted_; }

    void markDeleted() noexcept { deleted_ = true; }

    void print(std::ostream& os) const override;

    /// Text file format:
    ///   id: <id>
    ///   title: <title>
    ///   deleted: <true|false>
    ///   ---
    ///   <document text, verbatim>
    void writeText(std::ostream& os) const override;
    void readText(std::istream& is) override;

    bool operator==(const Document& other) const;

private:
    DocId id_ = 0;
    std::string title_;
    std::string text_;
    bool deleted_ = false;
};

} // namespace textsearch
