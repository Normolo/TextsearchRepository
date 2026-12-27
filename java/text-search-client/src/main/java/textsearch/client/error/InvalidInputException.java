package textsearch.client.error;

/** The command line or an input file is not usable; nothing was sent. */
public final class InvalidInputException extends ClientException {
    public InvalidInputException(String message) {
        super(message);
    }

    public InvalidInputException(String message, Throwable cause) {
        super(message, cause);
    }

    @Override
    public int exitCode() {
        return 2;
    }
}
