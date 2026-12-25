# Text search

Java and C++ text-search assignment.

## C++ text-search service (`cpp/`)

C++20 library implementing the inverted-index search engine (Task 1b), plus its use-case test driver (Task 1c).

```bash
cmake -S cpp -B cpp/build
cmake --build cpp/build
```

- `cpp/include/textsearch/`, `cpp/src/` — sources; `TextSearchService` is the entry point.
- `cpp/driver/` — Task 1c test driver: one routine per use case (UC01–UC11), invoked from `main()`.
- `cpp/test-output/task1/` — the driver's output, one text dump per use case.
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
