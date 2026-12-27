package textsearch.client.command;

import textsearch.client.history.HistoryStore;
import textsearch.client.history.SearchHistory;
import textsearch.client.output.ResultPrinter;
import textsearch.client.service.TextSearchGateway;

import java.io.IOException;

/** The collaborators a command works with. */
public record CommandContext(TextSearchGateway gateway, HistoryStore historyStore, ResultPrinter printer) {

    /** The saved history. An unreadable one is replaced, not fatal: it is only a convenience. */
    SearchHistory loadHistory() {
        try {
            return historyStore.load();
        } catch (IOException e) {
            printer.warning(e.getMessage() + "; starting a new history");
            return new SearchHistory();
        }
    }

    void saveHistory(SearchHistory history) {
        try {
            historyStore.save(history);
        } catch (IOException e) {
            printer.warning("the search history could not be saved: " + e);
        }
    }
}
