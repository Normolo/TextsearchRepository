# Text search

Java and C++ text-search assignment.

## C++ text-search service (`cpp/`)

C++20 library implementing the inverted-index search engine (Task 1b).

```bash
cmake -S cpp -B cpp/build
cmake --build cpp/build
```

- `cpp/include/textsearch/`, `cpp/src/` — sources; `TextSearchService` is the entry point.
- `cpp/config/textsearch.conf` — data directory, ranking (`overlap`/`tfidf`) and preprocessing options.
- `cpp/resources/stopwords_en.txt` — Snowball English stop-word list.
- Stemming (`stemming = true`) needs the Snowball `stemwords` tool: `sudo apt install libstemmer-tools`.
