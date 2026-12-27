package textsearch.client.error;

/** The requested document does not exist or was deleted (NOT_FOUND). */
public final class DocumentNotFoundException extends ServiceException {
    public DocumentNotFoundException(String message, Throwable cause) {
        super(message, cause);
    }

    @Override
    public int exitCode() {
        return 4;
    }
}
