package textsearch.client.history;

import java.io.IOException;

/** Keeps the search history between runs of the client. */
public interface HistoryStore {

    /** The saved history, or an empty one if nothing was saved yet. */
    SearchHistory load() throws IOException;

    void save(SearchHistory history) throws IOException;
}
