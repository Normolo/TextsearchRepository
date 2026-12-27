package textsearch.client.error;

/** The configuration file is missing or holds an invalid value. */
public final class ConfigurationException extends ClientException {
    public ConfigurationException(String message) {
        super(message);
    }

    public ConfigurationException(String message, Throwable cause) {
        super(message, cause);
    }

    @Override
    public int exitCode() {
        return 3;
    }
}
