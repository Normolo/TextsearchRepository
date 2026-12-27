package textsearch.client.output;

import textsearch.client.model.Document;
import textsearch.client.model.SearchHit;
import textsearch.client.model.SearchQuery;
import textsearch.client.model.SearchResults;

import java.io.PrintStream;
import java.util.List;
import java.util.Locale;
import java.util.stream.Collectors;

/** Formats everything the commands show to the user. */
public final class ResultPrinter {
    private final PrintStream out;
    private final PrintStream err;

    public ResultPrinter(PrintStream out, PrintStream err) {
        this.out = out;
        this.err = err;
    }

    public void uploaded(long documentId, String title) {
        out.printf("Uploaded \"%s\" as document %d.%n", title, documentId);
    }

    public void deleted(long documentId) {
        out.printf("Deleted document %d.%n", documentId);
    }

    public void document(Document document) {
        out.printf("Document %d: %s%n%n%s", document.id(), document.title(), document.text());
        if (!document.text().endsWith("\n")) {
            out.println();
        }
    }

    public void results(SearchResults results) {
        List<SearchHit> hits = results.hits();
        out.printf("%s for %s%n", switch (hits.size()) {
            case 0 -> "No documents found";
            case 1 -> "1 document found";
            default -> hits.size() + " documents found";
        }, describe(results.query()));
        for (int i = 0; i < hits.size(); i++) {
            SearchHit hit = hits.get(i);
            out.printf(Locale.ROOT, "%3d. [id %d] %s (score %.4f)%n",
                    i + 1, hit.documentId(), hit.title(), hit.score());
            hit.segments().forEach(segment -> out.printf("       - %s%n", segment));
        }
    }

    public void history(List<SearchQuery> queries) {
        if (queries.isEmpty()) {
            out.println("No searches yet.");
        }
        for (int i = 0; i < queries.size(); i++) {
            out.printf("%3d. %s%n", i + 1, describe(queries.get(i)));
        }
    }

    public void warning(String message) {
        err.println("warning: " + message);
    }

    private static String describe(SearchQuery query) {
        String keywords = query.keywords().stream()
                .map(keyword -> '"' + keyword + '"')
                .collect(Collectors.joining(" AND "));
        String limit = query.maxResults().isPresent() ? ", at most " + query.maxResults().getAsInt() : "";
        return keywords + limit + (query.includeSegments() ? ", with segments" : "");
    }
}
