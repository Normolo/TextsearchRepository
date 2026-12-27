package textsearch.client.model;

import java.util.List;
import java.util.Objects;

/**
 * One ranked search result. Immutable: the segments are copied, so later
 * changes to the caller's list cannot reach this object.
 */
public record SearchHit(long documentId, String title, double score, List<String> segments) {
    public SearchHit {
        Objects.requireNonNull(title, "title");
        segments = List.copyOf(segments);
    }
}
