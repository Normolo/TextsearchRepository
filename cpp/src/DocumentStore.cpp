#include "textsearch/DocumentStore.hpp"

#include "textsearch/Exceptions.hpp"

#include <algorithm>
#include <fstream>
#include <ostream>
#include <system_error>
#include <utility>

namespace fs = std::filesystem;

namespace textsearch {

DocumentStore::DocumentStore(fs::path directory) : directory_(std::move(directory)) {
    std::error_code ec;
    fs::create_directories(directory_, ec);
    if (ec) {
        throw PersistenceError("cannot create document directory '" + directory_.string() +
                               "': " + ec.message());
    }
}

std::size_t DocumentStore::loadAll() {
    Container loaded;
    std::size_t live = 0;
    DocId maxId = 0;

    for (const auto& entry : fs::directory_iterator(directory_)) {
        if (!entry.is_regular_file() || entry.path().extension() != ".txt") {
            continue;
        }
        std::ifstream in(entry.path(), std::ios::binary);
        if (!in) {
            throw PersistenceError("cannot open document file '" + entry.path().string() + "'");
        }
        auto document = std::make_unique<Document>();
        try {
            document->readText(in);
        } catch (const PersistenceError& e) {
            throw PersistenceError(entry.path().string() + ": " + e.what());
        }
        const DocId id = document->id();
        if (id == 0 || loaded.contains(id)) {
            throw PersistenceError(entry.path().string() + ": invalid or duplicate document id " +
                                   std::to_string(id));
        }
        live += document->isDeleted() ? 0 : 1;
        maxId = std::max(maxId, id);
        loaded.emplace(id, std::move(document));
    }

    documents_ = std::move(loaded);
    liveCount_ = live;
    nextId_ = maxId + 1;
    return documents_.size();
}

const Document& DocumentStore::add(std::string title, std::string text) {
    auto document = std::make_unique<Document>(nextId_, std::move(title), std::move(text));
    persist(*document); // persist first: if it throws, nothing changes in memory
    ++nextId_;
    ++liveCount_;
    const auto [it, inserted] = documents_.emplace(document->id(), std::move(document));
    return *it->second;
}

void DocumentStore::markDeleted(DocId id) {
    const auto it = documents_.find(id);
    if (it == documents_.end() || it->second->isDeleted()) {
        throw DocumentNotFoundError(id);
    }
    Document updated = *it->second; // copy, persist, then commit
    updated.markDeleted();
    persist(updated);
    *it->second = std::move(updated);
    --liveCount_;
}

const Document* DocumentStore::find(DocId id) const noexcept {
    const auto it = documents_.find(id);
    return it == documents_.end() ? nullptr : it->second.get();
}

bool DocumentStore::isLive(DocId id) const noexcept {
    const Document* document = find(id);
    return document != nullptr && !document->isDeleted();
}

fs::path DocumentStore::pathFor(DocId id) const {
    return directory_ / (std::to_string(id) + ".txt");
}

void DocumentStore::persist(const Document& document) const {
    // Write to a temporary file and rename, so a crash never leaves a
    // half-written document behind.
    const fs::path target = pathFor(document.id());
    const fs::path temporary = fs::path(target).concat(".tmp");
    {
        std::ofstream out(temporary, std::ios::binary | std::ios::trunc);
        if (!out) {
            throw PersistenceError("cannot write document file '" + temporary.string() + "'");
        }
        document.writeText(out);
    }
    std::error_code ec;
    fs::rename(temporary, target, ec);
    if (ec) {
        throw PersistenceError("cannot rename '" + temporary.string() + "': " + ec.message());
    }
}

void DocumentStore::print(std::ostream& os) const {
    os << "DocumentStore at " << directory_.string() << ": " << documents_.size()
       << " document(s), " << liveCount_ << " live, next id " << nextId_ << '\n';
    for (const auto& [id, document] : documents_) {
        os << "  " << *document << '\n';
    }
}

} // namespace textsearch
