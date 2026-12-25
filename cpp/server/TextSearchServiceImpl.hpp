#pragma once

#include "textsearch.grpc.pb.h"

#include "textsearch/TextSearchService.hpp"

#include <memory>
#include <mutex>

namespace textsearch::server {

/// gRPC service: implements the interface generated from textsearch.proto
/// by delegating every call to the Task 1 TextSearchService.
///
/// gRPC runs handlers on several threads, while the library is not
/// thread-safe (even a search writes to the stemmer's cache), so a single
/// mutex serialises all calls into it.
class TextSearchServiceImpl final : public rpc::TextSearch::Service {
public:
    explicit TextSearchServiceImpl(std::unique_ptr<TextSearchService> engine);

    grpc::Status UploadDocument(grpc::ServerContext* context,
                                const rpc::UploadDocumentRequest* request,
                                rpc::UploadDocumentResponse* response) override;

    grpc::Status DeleteDocument(grpc::ServerContext* context,
                                const rpc::DeleteDocumentRequest* request,
                                rpc::DeleteDocumentResponse* response) override;

    grpc::Status Search(grpc::ServerContext* context, const rpc::SearchRequest* request,
                        rpc::SearchResponse* response) override;

    grpc::Status GetDocument(grpc::ServerContext* context, const rpc::GetDocumentRequest* request,
                             rpc::GetDocumentResponse* response) override;

private:
    std::unique_ptr<TextSearchService> engine_;
    std::mutex mutex_;
};

} // namespace textsearch::server
