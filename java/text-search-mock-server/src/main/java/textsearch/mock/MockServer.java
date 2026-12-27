package textsearch.mock;

import io.grpc.Grpc;
import io.grpc.InsecureServerCredentials;
import io.grpc.Server;

import java.io.IOException;

/**
 * Stand-in for the C++ text-search server, for testing the client alone.
 *
 * <pre>java -jar text-search-mock-server.jar [PORT]   (default 50051)</pre>
 */
public final class MockServer {
    private static final int DEFAULT_PORT = 50051;

    private MockServer() {}

    public static void main(String[] args) throws IOException, InterruptedException {
        int port = args.length > 0 ? Integer.parseInt(args[0]) : DEFAULT_PORT;
        Server server = Grpc.newServerBuilderForPort(port, InsecureServerCredentials.create())
                .addService(new CannedTextSearchService())
                .intercept(new CallLogger(System.out))
                .build()
                .start();
        Runtime.getRuntime().addShutdownHook(new Thread(server::shutdownNow));
        System.out.println("mock text-search server listening on port " + server.getPort());
        server.awaitTermination();
    }
}
