#pragma once

// Conversions between the generated protobuf messages (textsearch::rpc) and
// the Task 1 library types (textsearch). Kept apart from the service class
// so the RPC handlers only deal with locking, calling the library and
// error handling.

#include "textsearch.pb.h"

#include "textsearch/Document.hpp"
#include "textsearch/Search.hpp"

#include <vector>

namespace textsearch::server {

/// Builds the library query. An unset max_results means "no limit"; a value
/// of 0 is passed through so the library rejects it with its own message.
[[nodiscard]] SearchQuery toSearchQuery(const rpc::SearchRequest& request);

/// Fills a response with the ranked hits, best first.
void fillSearchResponse(const std::vector<SearchResult>& results, rpc::SearchResponse& response);

/// Fills a response with a document's id, title and full text.
void fillDocumentResponse(const Document& document, rpc::GetDocumentResponse& response);

} // namespace textsearch::server
