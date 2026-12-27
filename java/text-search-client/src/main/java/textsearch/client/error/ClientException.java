package textsearch.client.error;

/**
 * Base of every error the client reports to its user. Each subclass decides
 * the process exit code, so the application handles them all in one place.
 */
public abstract class ClientException extends RuntimeException {
    protected ClientException(String message) {
        super(message);
    }

    protected ClientException(String message, Throwable cause) {
        super(message, cause);
    }

    /** Exit code of the command-line process for this kind of error. */
    public abstract int exitCode();
}
