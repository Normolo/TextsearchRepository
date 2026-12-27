# Text-search mock server

Java 21 stand-in for the C++ text-search server, for testing the client alone (Task 3c). It implements the
generated service API with canned answers and prints the method, request, response and status of every call.
Needs JDK 21 and Maven.

```bash
mvn package
java -jar target/text-search-mock-server.jar 50051
```

The canned answers, including the keywords that provoke errors, are listed in `CannedTextSearchService`.
