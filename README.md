# Text search

Java and C++ text-search assignment.

## C++ text-search service (`cpp/`)

C++20 library implementing the inverted-index search engine (Task 1b), its use-case test driver (Task 1c),
and a gRPC server exposing it (Task 2).

```bash
cmake -S cpp -B cpp/build
cmake --build cpp/build
```

- `cpp/include/textsearch/`, `cpp/src/` — sources; `TextSearchService` is the entry point.
- `cpp/driver/` — Task 1c test driver: one routine per use case (UC01–UC11), invoked from `main()`.
- `cpp/test-output/task1/` — the driver's output, one text dump per use case.
- `cpp/proto/textsearch.proto` — gRPC interface (Task 2a); `cpp/generated/` holds the protoc output.
- `cpp/server/` — gRPC server: service class, message conversion, exception-to-status mapping.
- `cpp/test-output/task2/` — grpcurl sessions against the server, one dump per method (Task 2b).
- `cpp/config/textsearch.conf` — data directory, ranking (`overlap`/`tfidf`) and preprocessing options.
- `cpp/resources/stopwords_en.txt` — Snowball English stop-word list.
- Stemming (`stemming = true`) needs the Snowball `stemwords` tool: `sudo apt install libstemmer-tools`.

### Task 1c test driver

Regenerate every use-case dump (builds the driver first; exits non-zero if any check fails):

```bash
cpp/scripts/run_task1_tests.sh
```

Run use cases directly (`--list` shows them all):

```bash
cpp/build/textsearch_driver UC03 UC04
```

Each step prints the operation, its input arguments, the result or exception, dumps of the index,
postings lists and document store where relevant, and `[PASS]`/`[FAIL]` checks against values worked
out by hand from the five fixture documents in `cpp/driver/Fixtures.hpp`.

### Task 2 gRPC server

Needs gRPC and Protobuf (`sudo apt install protobuf-compiler protobuf-compiler-grpc libgrpc++-dev
libprotobuf-dev`). Without them CMake skips the server and still builds Task 1. The generated sources in
`cpp/generated/` are refreshed automatically whenever `textsearch.proto` changes.

```bash
cpp/build/textsearch_server --config cpp/config/textsearch.conf --address 0.0.0.0:50051
```

The ranking scheme and preprocessing come from the configuration file, not from requests. Errors are
returned as gRPC status codes: `NOT_FOUND` for unknown or deleted documents, `INVALID_ARGUMENT` for bad
uploads and queries, `INTERNAL` otherwise. The server enables reflection, so grpcurl needs no `.proto`:

```bash
grpcurl -plaintext localhost:50051 list textsearch.rpc.TextSearch
grpcurl -plaintext -d '{"keywords": ["caesar", "rome"], "max_results": 2}' localhost:50051 textsearch.rpc.TextSearch/Search
```

Regenerate the Task 2b dumps (needs `grpcurl` on `PATH` or `GRPCURL=/path/to/grpcurl`, plus `jq`; exits
non-zero if any check fails):

```bash
cpp/scripts/run_task2_tests.sh
```

## Java client and mock server (`java/`)

Two independent Maven projects for JDK 21 (`sudo apt install openjdk-21-jdk maven`), each with its own
`pom.xml`, copy of `textsearch.proto` and generated sources:

- `java/text-search-client/` — Task 3b command-line client.
- `java/text-search-mock-server/` — Task 3c mock gRPC server with canned answers.
- `java/test-output/task3/` — command-line sessions against the mock server, one dump per command.

Regenerate the Task 3c dumps (builds both projects; exits non-zero if any check fails, or if a copy of the
`.proto` differs from the C++ server's):

```bash
java/scripts/run_task3_tests.sh
```

The client also works against the C++ server: start `cpp/build/textsearch_server`, then run
`java/text-search-client/textsearch`.
