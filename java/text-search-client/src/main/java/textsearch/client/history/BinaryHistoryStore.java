package textsearch.client.history;

import textsearch.client.error.InvalidInputException;
import textsearch.client.model.SearchForm;
import textsearch.client.model.SearchQuery;

import java.io.BufferedInputStream;
import java.io.BufferedOutputStream;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.EOFException;
import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.StandardCopyOption;
import java.util.ArrayList;
import java.util.List;

/**
 * Stores the history in a small binary file through data streams:
 *
 * <pre>
 * int magic "TSCH", int version, int number of searches, then per search:
 *   int number of keywords, UTF each keyword,
 *   int maximum results (0 = no limit), boolean include segments
 * </pre>
 */
public final class BinaryHistoryStore implements HistoryStore {
    private static final int MAGIC = 0x54534348; // "TSCH"
    private static final int VERSION = 1;

    private final Path file;

    public BinaryHistoryStore(Path file) {
        this.file = file;
    }

    @Override
    public SearchHistory load() throws IOException {
        SearchHistory history = new SearchHistory();
        if (Files.notExists(file)) {
            return history;
        }
        try (DataInputStream in = new DataInputStream(new BufferedInputStream(Files.newInputStream(file)))) {
            if (in.readInt() != MAGIC || in.readInt() != VERSION) {
                throw new IOException("not a search history file: " + file);
            }
            int count = in.readInt();
            for (int i = 0; i < count; i++) {
                history.add(readForm(in));
            }
        } catch (EOFException | InvalidInputException e) {
            throw new IOException("search history file is damaged: " + file, e);
        }
        return history;
    }

    /** Writes a temporary file first, so a failed save keeps the old history. */
    @Override
    public void save(SearchHistory history) throws IOException {
        Path temporary = file.resolveSibling(file.getFileName() + ".tmp");
        try (DataOutputStream out = new DataOutputStream(
                new BufferedOutputStream(Files.newOutputStream(temporary)))) {
            List<SearchQuery> queries = history.queries();
            out.writeInt(MAGIC);
            out.writeInt(VERSION);
            out.writeInt(queries.size());
            for (SearchQuery query : queries) {
                writeQuery(out, query);
            }
        }
        Files.move(temporary, file, StandardCopyOption.REPLACE_EXISTING);
    }

    private static void writeQuery(DataOutputStream out, SearchQuery query) throws IOException {
        out.writeInt(query.keywords().size());
        for (String keyword : query.keywords()) {
            out.writeUTF(keyword);
        }
        out.writeInt(query.maxResults().orElse(0));
        out.writeBoolean(query.includeSegments());
    }

    private static SearchForm readForm(DataInputStream in) throws IOException {
        List<String> keywords = new ArrayList<>();
        int count = in.readInt();
        for (int i = 0; i < count; i++) {
            keywords.add(in.readUTF());
        }
        SearchForm form = new SearchForm(keywords);
        int maxResults = in.readInt();
        if (maxResults != 0) {
            form.limitTo(maxResults);
        }
        if (in.readBoolean()) {
            form.includeSegments();
        }
        form.toQuery(); // rejects values that no valid search can have
        return form;
    }
}
