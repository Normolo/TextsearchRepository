#include "TextSearchServiceImpl.hpp"

#include "MessageConversion.hpp"
#include "StatusMapping.hpp"

#include <iostream>
#include <utility>

namespace textsearch::server {

TextSearchServiceImpl::TextSearchServiceImpl(std::unique_ptr<TextSearchService> engine)
    : engine_(std::move(engine)) {}

grpc::Status TextSearchServiceImpl::UploadDocument(grpc::ServerContext* /*context*/,
                                                   const rpc::UploadDocumentRequest* request,
                                                   rpc::UploadDocumentResponse* response) {
    return handleErrors("UploadDocument", [&] {
        const std::scoped_lock lock(mutex_);
        const DocId id = engine_->upload(request->title(), request->text());
        response->set_document_id(id);
        std::clog << "[server] UploadDocument -> document " << id << '\n';
    });
}

grpc::Status TextSearchServiceImpl::DeleteDocument(grpc::ServerContext* /*context*/,
                                                   const rpc::DeleteDocumentRequest* request,
                                                   rpc::DeleteDocumentResponse* /*response*/) {
    return handleErrors("DeleteDocument", [&] {
        const std::scoped_lock lock(mutex_);
        engine_->remove(request->document_id());
        std::clog << "[server] DeleteDocument " << request->document_id() << " -> deleted\n";
    });
}

grpc::Status TextSearchServiceImpl::Search(grpc::ServerContext* /*context*/,
                                           const rpc::SearchRequest* request,
                                           rpc::SearchResponse* response) {
    return handleErrors("Search", [&] {
        const SearchQuery query = toSearchQuery(*request);
        const std::scoped_lock lock(mutex_);
        const std::vector<SearchResult> results = engine_->search(query);
        fillSearchResponse(results, *response);
        std::clog << "[server] Search " << query << " -> " << results.size() << " hit(s)\n";
    });
}

grpc::Status TextSearchServiceImpl::GetDocument(grpc::ServerContext* /*context*/,
                                                const rpc::GetDocumentRequest* request,
                                                rpc::GetDocumentResponse* response) {
    return handleErrors("GetDocument", [&] {
        const std::scoped_lock lock(mutex_);
        fillDocumentResponse(engine_->document(request->document_id()), *response);
        std::clog << "[server] GetDocument " << request->document_id() << " -> found\n";
    });
}

} // namespace textsearch::server
