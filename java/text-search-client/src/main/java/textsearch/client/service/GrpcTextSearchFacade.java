package textsearch.client.service;

import io.grpc.Grpc;
import io.grpc.InsecureChannelCredentials;
import io.grpc.ManagedChannel;
import io.grpc.Status;
import io.grpc.StatusRuntimeException;
import textsearch.client.config.ClientConfig;
import textsearch.client.error.DocumentNotFoundException;
import textsearch.client.error.RequestRejectedException;
import textsearch.client.error.ServiceException;
import textsearch.client.error.ServiceUnavailableException;
import textsearch.client.model.Document;
import textsearch.client.model.SearchQuery;
import textsearch.client.model.SearchResults;
import textsearch.rpc.DeleteDocumentRequest;
import textsearch.rpc.GetDocumentRequest;
import textsearch.rpc.TextSearchGrpc;
import textsearch.rpc.TextSearchGrpc.TextSearchBlockingStub;
import textsearch.rpc.UploadDocumentRequest;

import java.util.concurrent.TimeUnit;
import java.util.function.Function;

/**
 * Facade over gRPC: the only class that deals with the channel, the
 * generated stub, deadlines and status codes. Callers see plain methods,
 * model objects and the client's own exceptions.
 */
public final class GrpcTextSearchFacade implements TextSearchGateway {
    private final ClientConfig config;
    private final ManagedChannel channel;
    private final TextSearchBlockingStub stub;

    /** Prepares the channel; gRPC connects when the first call is made. */
    public GrpcTextSearchFacade(ClientConfig config) {
        this.config = config;
        this.channel = Grpc.newChannelBuilderForAddress(
                config.host(), config.port(), InsecureChannelCredentials.create()).build();
        this.stub = TextSearchGrpc.newBlockingStub(channel);
    }

    @Override
    public long upload(String title, String text) {
        UploadDocumentRequest request = UploadDocumentRequest.newBuilder()
                .setTitle(title)
                .setText(text)
                .build();
        return MessageConverter.toId(call(service -> service.uploadDocument(request)).getDocumentId());
    }

    @Override
    public void delete(long documentId) {
        DeleteDocumentRequest request = DeleteDocumentRequest.newBuilder()
                .setDocumentId(MessageConverter.toUint32(documentId))
                .build();
        call(service -> service.deleteDocument(request));
    }

    @Override
    public SearchResults search(SearchQuery query) {
        return MessageConverter.toResults(query,
                call(service -> service.search(MessageConverter.toRequest(query))));
    }

    @Override
    public Document getDocument(long documentId) {
        GetDocumentRequest request = GetDocumentRequest.newBuilder()
                .setDocumentId(MessageConverter.toUint32(documentId))
                .build();
        return MessageConverter.toDocument(call(service -> service.getDocument(request)));
    }

    @Override
    public void close() {
        channel.shutdownNow();
    }

    /** Makes one call with the configured deadline and translates failures. */
    private <T> T call(Function<TextSearchBlockingStub, T> rpc) {
        try {
            return rpc.apply(stub.withDeadlineAfter(config.timeout().toMillis(), TimeUnit.MILLISECONDS));
        } catch (StatusRuntimeException e) {
            throw translate(e);
        }
    }

    private ServiceException translate(StatusRuntimeException e) {
        Status status = e.getStatus();
        String details = status.getDescription() == null ? "no details given" : status.getDescription();
        String address = config.host() + ":" + config.port();
        return switch (status.getCode()) {
            case NOT_FOUND -> new DocumentNotFoundException(details, e);
            case INVALID_ARGUMENT -> new RequestRejectedException(
                    "the service rejected the request: " + details, e);
            case UNAVAILABLE -> new ServiceUnavailableException(
                    "cannot reach the text-search service at " + address, e);
            case DEADLINE_EXCEEDED -> new ServiceUnavailableException(
                    "the text-search service at " + address + " did not answer within "
                            + config.timeout().toSeconds() + " s", e);
            default -> new ServiceException(
                    "the service failed (" + status.getCode() + "): " + details, e);
        };
    }
}
