package textsearch.client.config;

import textsearch.client.error.ConfigurationException;

import java.io.IOException;
import java.io.Reader;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.NoSuchFileException;
import java.nio.file.Path;
import java.time.Duration;
import java.util.Properties;

/**
 * The client's settings, read once at startup from a properties file.
 * Immutable.
 *
 * <pre>
 * server.host              where the text-search service runs (required)
 * server.port              its port, 1 to 65535 (required)
 * request.timeout.seconds  how long to wait for an answer (default 10)
 * history.file             saved searches (default search-history.bin);
 *                          relative paths start at the file's own directory
 * </pre>
 */
public record ClientConfig(String host, int port, Duration timeout, Path historyFile) {

    public static ClientConfig load(Path file) {
        Properties properties = new Properties();
        try (Reader reader = Files.newBufferedReader(file, StandardCharsets.UTF_8)) {
            properties.load(reader);
        } catch (NoSuchFileException e) {
            throw new ConfigurationException("configuration file not found: " + file, e);
        } catch (IOException | IllegalArgumentException e) {
            throw new ConfigurationException("cannot read configuration file " + file + ": " + e.getMessage(), e);
        }
        String history = properties.getProperty("history.file", "search-history.bin").strip();
        return new ClientConfig(
                required(properties, "server.host"),
                number(required(properties, "server.port"), "server.port", 65_535),
                Duration.ofSeconds(number(properties.getProperty("request.timeout.seconds", "10"),
                        "request.timeout.seconds", 3_600)),
                file.resolveSibling(history));
    }

    private static String required(Properties properties, String key) {
        String value = properties.getProperty(key, "").strip();
        if (value.isEmpty()) {
            throw new ConfigurationException("configuration key '" + key + "' is missing");
        }
        return value;
    }

    private static int number(String value, String key, int max) {
        try {
            int number = Integer.parseInt(value.strip());
            if (number >= 1 && number <= max) {
                return number;
            }
        } catch (NumberFormatException e) {
            // Reported below, together with numbers that are out of range.
        }
        throw new ConfigurationException("configuration key '" + key + "' must be a number from 1 to "
                + max + ", got '" + value + "'");
    }
}
