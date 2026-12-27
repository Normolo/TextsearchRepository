package textsearch.client.model;

import java.util.List;
import java.util.Objects;

/** The answer to a query: its hits, best match first. Immutable. */
public record SearchResults(SearchQuery query, List<SearchHit> hits) {
    public SearchResults {
        Objects.requireNonNull(query, "query");
        hits = List.copyOf(hits);
    }
}
