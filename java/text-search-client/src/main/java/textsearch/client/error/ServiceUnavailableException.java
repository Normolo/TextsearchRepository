package textsearch.client.error;

/** The service could not be reached or did not answer in time. */
public final class ServiceUnavailableException extends ServiceException {
    public ServiceUnavailableException(String message, Throwable cause) {
        super(message, cause);
    }

    @Override
    public int exitCode() {
        return 6;
    }
}
