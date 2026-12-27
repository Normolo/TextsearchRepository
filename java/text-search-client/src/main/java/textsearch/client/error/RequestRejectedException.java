package textsearch.client.error;

/** The service refused the request as invalid (INVALID_ARGUMENT). */
public final class RequestRejectedException extends ServiceException {
    public RequestRejectedException(String message, Throwable cause) {
        super(message, cause);
    }

    @Override
    public int exitCode() {
        return 5;
    }
}
