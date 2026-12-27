package textsearch.client.error;

/** The service failed to answer a request. Also the base of the more specific failures. */
public class ServiceException extends ClientException {
    public ServiceException(String message, Throwable cause) {
        super(message, cause);
    }

    @Override
    public int exitCode() {
        return 1;
    }
}
