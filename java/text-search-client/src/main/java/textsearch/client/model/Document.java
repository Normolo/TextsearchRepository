package textsearch.client.model;

import java.util.Objects;

/** A stored document with its full text. Immutable. */
public record Document(long id, String title, String text) {
    public Document {
        Objects.requireNonNull(title, "title");
        Objects.requireNonNull(text, "text");
    }
}
