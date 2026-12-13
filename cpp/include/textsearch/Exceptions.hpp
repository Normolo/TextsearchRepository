#pragma once

#include "textsearch/Types.hpp"

#include <stdexcept>
#include <string>

namespace textsearch {

/// Root of the service's exception hierarchy. Callers (e.g. the gRPC layer)
/// can catch this to handle every service error, or a subclass to map
/// specific failures to specific status codes.
class TextSearchError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

/// Missing or malformed configuration.
class ConfigError : public TextSearchError {
public:
    using TextSearchError::TextSearchError;
};

/// A caller supplied an invalid argument (empty document, empty query, ...).
class InvalidArgumentError : public TextSearchError {
public:
    using TextSearchError::TextSearchError;
};

/// A query that contains no searchable terms once preprocessed.
class InvalidQueryError : public InvalidArgumentError {
public:
    using InvalidArgumentError::InvalidArgumentError;
};

/// The requested document does not exist or has been deleted.
class DocumentNotFoundError : public TextSearchError {
public:
    explicit DocumentNotFoundError(DocId id)
        : TextSearchError("document " + std::to_string(id) + " not found"), id_(id) {}

    [[nodiscard]] DocId id() const noexcept { return id_; }

private:
    DocId id_;
};

/// Reading or writing persisted data failed.
class PersistenceError : public TextSearchError {
public:
    using TextSearchError::TextSearchError;
};

/// The persisted index was built with different preprocessing settings
/// and therefore cannot be reused.
class IndexMismatchError : public PersistenceError {
public:
    using PersistenceError::PersistenceError;
};

/// The external stemmer (stemwords) could not be run or misbehaved.
class StemmerError : public TextSearchError {
public:
    using TextSearchError::TextSearchError;
};

} // namespace textsearch
