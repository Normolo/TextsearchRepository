package textsearch.mock;

import io.grpc.Status;
import io.grpc.stub.StreamObserver;
import textsearch.rpc.DeleteDocumentRequest;
import textsearch.rpc.DeleteDocumentResponse;
import textsearch.rpc.GetDocumentRequest;
import textsearch.rpc.GetDocumentResponse;
import textsearch.rpc.SearchHit;
import textsearch.rpc.SearchRequest;
import textsearch.rpc.SearchResponse;
import textsearch.rpc.TextSearchGrpc;
import textsearch.rpc.UploadDocumentRequest;
import textsearch.rpc.UploadDocumentResponse;

import java.util.List;
import java.util.Map;

/**
 * Minimal implementation of the generated service API with canned answers.
 * Nothing is stored or searched, so the same request always gets the same
 * answer:
 *
 * <pre>
 * UploadDocument   always id 101; a title of "rejected" gives INVALID_ARGUMENT
 * GetDocument      documents 1, 2 and 4; any other id gives NOT_FOUND
 * DeleteDocument   succeeds for 1, 2 and 4; any other id gives NOT_FOUND
 * Search           the same three hits whatever the keywords, cut to
 *                  max_results and without segments unless asked for, except:
 *                    "nothing"  no hits
 *                    "the"      INVALID_ARGUMENT, like a stop-word-only query
 *                    "crash"    INTERNAL
 *                    "slow"     no answer at all, so the client's deadline passes
 * </pre>
 */
final class CannedTextSearchService extends TextSearchGrpc.TextSearchImplBase {
    private static final int UPLOADED_ID = 101;

    private static final Map<Integer, GetDocumentResponse> DOCUMENTS = Map.of(
            1, document(1, "Julius Caesar", """
                    Julius Caesar crossed the Rubicon and marched on Rome. The Senate feared Caesar.
                    """),
            2, document(2, "Rome", """
                    Roads led to Rome, and trade made Rome rich. Caesar was born in Rome.
                    """),
            4, document(4, "The Senate", """
                    The Senate of Rome met in the Curia. Senators debated laws and warned Caesar.
                    """));

    private static final List<SearchHit> HITS = List.of(
            hit(2, "Rome", 0.8874, "Roads led to Rome, and trade made Rome rich.", "Caesar was born in Rome."),
            hit(1, "Julius Caesar", 0.2218, "Julius Caesar crossed the Rubicon and marched on Rome.",
                    "The Senate feared Caesar."),
            hit(4, "The Senate", 0.2218, "The Senate of Rome met in the Curia.",
                    "Senators debated laws and warned Caesar."));

    @Override
    public void uploadDocument(UploadDocumentRequest request, StreamObserver<UploadDocumentResponse> observer) {
        if (request.getTitle().equals("rejected")) {
            fail(observer, Status.INVALID_ARGUMENT, "document title must not be empty");
            return;
        }
        reply(observer, UploadDocumentResponse.newBuilder().setDocumentId(UPLOADED_ID).build());
    }

    @Override
    public void getDocument(GetDocumentRequest request, StreamObserver<GetDocumentResponse> observer) {
        GetDocumentResponse document = DOCUMENTS.get(request.getDocumentId());
        if (document == null) {
            failNotFound(observer, request.getDocumentId());
        } else {
            reply(observer, document);
        }
    }

    @Override
    public void deleteDocument(DeleteDocumentRequest request, StreamObserver<DeleteDocumentResponse> observer) {
        if (DOCUMENTS.containsKey(request.getDocumentId())) {
            reply(observer, DeleteDocumentResponse.getDefaultInstance());
        } else {
            failNotFound(observer, request.getDocumentId());
        }
    }

    @Override
    public void search(SearchRequest request, StreamObserver<SearchResponse> observer) {
        List<String> keywords = request.getKeywordsList();
        if (keywords.contains("the")) {
            fail(observer, Status.INVALID_ARGUMENT, "query has no searchable terms after preprocessing");
        } else if (keywords.contains("crash")) {
            fail(observer, Status.INTERNAL, "cannot write index file");
        } else if (keywords.contains("nothing")) {
            reply(observer, SearchResponse.getDefaultInstance());
        } else if (!keywords.contains("slow")) {
            reply(observer, cannedHits(request));
        }
    }

    private static SearchResponse cannedHits(SearchRequest request) {
        long limit = request.hasMaxResults() ? Integer.toUnsignedLong(request.getMaxResults()) : HITS.size();
        return SearchResponse.newBuilder()
                .addAllHits(HITS.stream()
                        .limit(limit)
                        .map(hit -> request.getIncludeSegments()
                                ? hit
                                : hit.toBuilder().clearSegments().build())
                        .toList())
                .build();
    }

    private static <T> void reply(StreamObserver<T> observer, T response) {
        observer.onNext(response);
        observer.onCompleted();
    }

    private static void failNotFound(StreamObserver<?> observer, int documentId) {
        fail(observer, Status.NOT_FOUND, "document " + Integer.toUnsignedString(documentId) + " not found");
    }

    private static void fail(StreamObserver<?> observer, Status status, String description) {
        observer.onError(status.withDescription(description).asRuntimeException());
    }

    private static GetDocumentResponse document(int id, String title, String text) {
        return GetDocumentResponse.newBuilder().setDocumentId(id).setTitle(title).setText(text).build();
    }

    private static SearchHit hit(int id, String title, double score, String... segments) {
        return SearchHit.newBuilder()
                .setDocumentId(id)
                .setTitle(title)
                .setScore(score)
                .addAllSegments(List.of(segments))
                .build();
    }
}
