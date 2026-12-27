package textsearch.mock;

import com.google.protobuf.MessageOrBuilder;
import com.google.protobuf.TextFormat;
import io.grpc.ForwardingServerCall.SimpleForwardingServerCall;
import io.grpc.ForwardingServerCallListener.SimpleForwardingServerCallListener;
import io.grpc.Metadata;
import io.grpc.ServerCall;
import io.grpc.ServerCallHandler;
import io.grpc.ServerInterceptor;
import io.grpc.Status;

import java.io.PrintStream;

/**
 * Prints the method, request, response and status code of every call, so a
 * test session shows what went over the wire and not only what the client
 * made of it.
 */
final class CallLogger implements ServerInterceptor {
    private final PrintStream out;

    CallLogger(PrintStream out) {
        this.out = out;
    }

    @Override
    public <Q, R> ServerCall.Listener<Q> interceptCall(
            ServerCall<Q, R> call, Metadata headers, ServerCallHandler<Q, R> next) {
        out.println("method:   " + call.getMethodDescriptor().getFullMethodName());

        ServerCall<Q, R> loggedCall = new SimpleForwardingServerCall<>(call) {
            @Override
            public void sendMessage(R response) {
                out.println("response: " + format(response));
                super.sendMessage(response);
            }

            @Override
            public void close(Status status, Metadata trailers) {
                String description = status.getDescription() == null ? "" : " (" + status.getDescription() + ")";
                out.println("status:   " + status.getCode() + description);
                super.close(status, trailers);
            }
        };

        return new SimpleForwardingServerCallListener<>(next.startCall(loggedCall, headers)) {
            @Override
            public void onMessage(Q request) {
                out.println("request:  " + format(request));
                super.onMessage(request);
            }

            @Override
            public void onCancel() {
                out.println("status:   CANCELLED (the client stopped waiting)");
                super.onCancel();
            }
        };
    }

    private static String format(Object message) {
        return "{" + TextFormat.printer().shortDebugString((MessageOrBuilder) message) + "}";
    }
}
