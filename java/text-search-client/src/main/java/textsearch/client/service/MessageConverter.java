package textsearch.client.service;

import textsearch.client.model.Document;
import textsearch.client.model.SearchHit;
import textsearch.client.model.SearchQuery;
import textsearch.client.model.SearchResults;
import textsearch.rpc.GetDocumentResponse;
import textsearch.rpc.SearchRequest;
import textsearch.rpc.SearchResponse;

/**
 * Converts between the generated protobuf messages and the client's model.
 * Protobuf's uint32 is a signed int in Java, so identifiers are converted
 * as unsigned values.
 */
final class MessageConverter {
    private MessageConverter() {}

    static SearchRequest toRequest(SearchQuery query) {
        SearchRequest.Builder request = SearchRequest.newBuilder()
                .addAllKeywords(query.keywords())
                .setIncludeSegments(query.includeSegments());
        query.maxResults().ifPresent(request::setMaxResults);
        return request.build();
    }

    static SearchResults toResults(SearchQuery query, SearchResponse response) {
        return new SearchResults(query, response.getHitsList().stream()
                .map(hit -> new SearchHit(toId(hit.getDocumentId()), hit.getTitle(), hit.getScore(),
                        hit.getSegmentsList()))
                .toList());
    }

    static Document toDocument(GetDocumentResponse response) {
        return new Document(toId(response.getDocumentId()), response.getTitle(), response.getText());
    }

    static long toId(int uint32) {
        return Integer.toUnsignedLong(uint32);
    }

    /** The commands only accept identifiers that fit in a uint32. */
    static int toUint32(long documentId) {
        return (int) documentId;
    }
}
