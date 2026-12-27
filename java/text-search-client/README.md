# Text-search client

Java 21 command-line client for the gRPC text-search service (Task 3b). Needs JDK 21 and Maven.

```bash
mvn package
./textsearch help
```

The service's address is read from `config/client.properties` (`--config FILE` selects another file).

```bash
./textsearch upload notes.txt --title "My notes"
./textsearch search caesar rome --max 5 --segments
./textsearch refine senate
./textsearch get 1
./textsearch delete 1
```

`mvn package` generates the protobuf and gRPC classes from `src/main/proto/textsearch.proto` into
`src/generated/java`, which is kept in the repository.
