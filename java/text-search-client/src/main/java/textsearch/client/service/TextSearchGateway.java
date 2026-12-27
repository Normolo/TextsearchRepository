package textsearch.client.service;

import textsearch.client.model.Document;
import textsearch.client.model.SearchQuery;
import textsearch.client.model.SearchResults;

/**
 * What the commands need from the text-search service. They depend on this
 * interface only, so nothing outside the implementing class knows that the
 * service is reached over gRPC.
 *
 * <p>Every method throws a {@link textsearch.client.error.ServiceException}
 * if the service refuses the request or cannot be reached.
 */
public interface TextSearchGateway extends AutoCloseable {

    /** Stores a document and returns the identifier it was given. */
    long upload(String title, String text);

    void delete(long documentId);

    SearchResults search(SearchQuery query);

    Document getDocument(long documentId);

    @Override
    void close();
}
