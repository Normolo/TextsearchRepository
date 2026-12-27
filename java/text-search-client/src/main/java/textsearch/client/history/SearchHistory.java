package textsearch.client.history;

import textsearch.client.model.SearchForm;
import textsearch.client.model.SearchQuery;

import java.util.ArrayList;
import java.util.List;
import java.util.Optional;

/**
 * The most recent successful searches, oldest first. Forms are mutable, so
 * they are deep-copied on the way in and on the way out: nobody outside
 * this class can change an entry that has been recorded.
 */
public final class SearchHistory {
    static final int MAX_ENTRIES = 20;

    private final List<SearchForm> entries = new ArrayList<>();

    public void add(SearchForm form) {
        entries.add(form.deepCopy());
        if (entries.size() > MAX_ENTRIES) {
            entries.removeFirst();
        }
    }

    /** A copy of the latest search, free for the caller to change. */
    public Optional<SearchForm> latest() {
        return entries.isEmpty() ? Optional.empty() : Optional.of(entries.getLast().deepCopy());
    }

    /** All searches as immutable queries, in an unmodifiable list. */
    public List<SearchQuery> queries() {
        return entries.stream().map(SearchForm::toQuery).toList();
    }
}
