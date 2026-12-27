package textsearch.client.model;

import textsearch.client.error.InvalidInputException;

import java.util.List;
import java.util.Objects;
import java.util.OptionalInt;

/**
 * A validated query: every keyword must occur in a matching document.
 * Immutable, so the query that was sent is the one shown with its results.
 *
 * @param maxResults largest number of results wanted; empty means no limit
 */
public record SearchQuery(List<String> keywords, OptionalInt maxResults, boolean includeSegments) {
    public SearchQuery {
        keywords = List.copyOf(keywords);
        Objects.requireNonNull(maxResults, "maxResults");
        if (keywords.isEmpty() || keywords.stream().anyMatch(String::isBlank)) {
            throw new InvalidInputException("a search needs at least one keyword, and none may be blank");
        }
        if (maxResults.isPresent() && maxResults.getAsInt() <= 0) {
            throw new InvalidInputException("the maximum number of results must be positive");
        }
    }
}
