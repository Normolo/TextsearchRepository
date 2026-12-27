package textsearch.client.model;

import java.util.ArrayList;
import java.util.Collection;
import java.util.List;
import java.util.OptionalInt;

/**
 * A search while it is being put together: mutable, unlike the
 * {@link SearchQuery} it produces. The refine command takes a deep copy of
 * an earlier form and changes the copy, leaving the original as it was.
 */
public final class SearchForm {

    /** The optional parts of a search. Mutable, and owned by one form. */
    private static final class Options {
        private Integer maxResults; // null = no limit
        private boolean includeSegments;

        private Options copy() {
            Options copy = new Options();
            copy.maxResults = maxResults;
            copy.includeSegments = includeSegments;
            return copy;
        }
    }

    private final List<String> keywords;
    private final Options options;

    public SearchForm(Collection<String> keywords) {
        this(new ArrayList<>(keywords), new Options());
    }

    private SearchForm(List<String> keywords, Options options) {
        this.keywords = keywords;
        this.options = options;
    }

    /**
     * An independent copy. The keyword list and the options object are both
     * duplicated; sharing either would let a change to the copy show up in
     * the original. The keywords themselves are immutable strings.
     */
    public SearchForm deepCopy() {
        return new SearchForm(new ArrayList<>(keywords), options.copy());
    }

    /** Adds the other form's new keywords, and its options where they are set. */
    public void mergeFrom(SearchForm other) {
        other.keywords.stream().filter(keyword -> !keywords.contains(keyword)).forEach(keywords::add);
        if (other.options.maxResults != null) {
            options.maxResults = other.options.maxResults;
        }
        options.includeSegments |= other.options.includeSegments;
    }

    public void limitTo(int maxResults) {
        options.maxResults = maxResults;
    }

    public void includeSegments() {
        options.includeSegments = true;
    }

    /** Validates the form and freezes it into a query. */
    public SearchQuery toQuery() {
        OptionalInt limit = options.maxResults == null
                ? OptionalInt.empty()
                : OptionalInt.of(options.maxResults);
        return new SearchQuery(keywords, limit, options.includeSegments);
    }
}
