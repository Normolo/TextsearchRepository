#pragma once

#include "textsearch/Document.hpp"
#include "textsearch/Interfaces.hpp"
#include "textsearch/Types.hpp"

#include <filesystem>
#include <map>
#include <memory>
#include <string>

namespace textsearch {

/// Owns every document (live and deleted) and persists each one as a text
/// file `<dir>/<id>.txt`.
class DocumentStore final : public Printable {
public:
    using Container = std::map<DocId, std::unique_ptr<Document>>;

    explicit DocumentStore(std::filesystem::path directory);

    DocumentStore(const DocumentStore&) = delete;
    DocumentStore& operator=(const DocumentStore&) = delete;
    DocumentStore(DocumentStore&&) noexcept = default;
    DocumentStore& operator=(DocumentStore&&) noexcept = default;
    ~DocumentStore() override = default;

    /// Loads every `*.txt` document in the directory, replacing the
    /// in-memory contents. Returns the number of documents loaded.
    std::size_t loadAll();

    /// Assigns the next identifier, persists the document and returns it.
    const Document& add(std::string title, std::string text);

    /// Flags a live document as deleted and persists the flag.
    /// Throws DocumentNotFoundError if absent or already deleted.
    void markDeleted(DocId id);

    /// Any document, live or deleted; nullptr if the id was never assigned.
    [[nodiscard]] const Document* find(DocId id) const noexcept;

    [[nodiscard]] bool isLive(DocId id) const noexcept;
    [[nodiscard]] std::size_t size() const noexcept { return documents_.size(); }
    [[nodiscard]] std::size_t liveCount() const noexcept { return liveCount_; }
    [[nodiscard]] DocId nextId() const noexcept { return nextId_; }
    [[nodiscard]] const Container& documents() const noexcept { return documents_; }
    [[nodiscard]] const std::filesystem::path& directory() const noexcept { return directory_; }

    void print(std::ostream& os) const override;

private:
    [[nodiscard]] std::filesystem::path pathFor(DocId id) const;
    void persist(const Document& document) const;

    std::filesystem::path directory_;
    // unique_ptr keeps each Document at a stable address, so references
    // handed out by add()/find() stay valid while the map grows.
    Container documents_;
    std::size_t liveCount_ = 0;
    DocId nextId_ = 1;
};

} // namespace textsearch
