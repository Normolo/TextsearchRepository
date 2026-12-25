#include "MessageConversion.hpp"

namespace textsearch::server {

SearchQuery toSearchQuery(const rpc::SearchRequest& request) {
    SearchQuery query;
    query.keywords.assign(request.keywords().begin(), request.keywords().end());
    if (request.has_max_results()) {
        query.maxResults = request.max_results();
    }
    query.includeSegments = request.include_segments();
    return query;
}

void fillSearchResponse(const std::vector<SearchResult>& results, rpc::SearchResponse& response) {
    response.mutable_hits()->Reserve(static_cast<int>(results.size()));
    for (const SearchResult& result : results) {
        rpc::SearchHit* hit = response.add_hits();
        hit->set_document_id(result.id);
        hit->set_title(result.title);
        hit->set_score(result.score);
        for (const std::string& segment : result.segments) {
            hit->add_segments(segment);
        }
    }
}

void fillDocumentResponse(const Document& document, rpc::GetDocumentResponse& response) {
    response.set_document_id(document.id());
    response.set_title(document.title());
    response.set_text(document.text());
}

} // namespace textsearch::server
