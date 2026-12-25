#pragma once

// Translation of library exceptions into gRPC status codes. Every RPC
// handler runs its body through handleErrors(), so this is the only place
// that knows which exception means which status.

#include <grpcpp/support/status.h>

#include <exception>
#include <string_view>

namespace textsearch::server {

/// Maps the exception currently being handled to a status:
///   DocumentNotFoundError                      -> NOT_FOUND
///   InvalidArgumentError (and InvalidQueryError) -> INVALID_ARGUMENT
///   any other exception                        -> INTERNAL
/// Must be called from inside a catch block.
[[nodiscard]] grpc::Status statusFromCurrentException(std::string_view method);

/// Runs body() and returns OK, or the mapped status if it throws.
template <typename Body>
[[nodiscard]] grpc::Status handleErrors(std::string_view method, Body&& body) {
    try {
        body();
        return grpc::Status::OK;
    } catch (...) {
        return statusFromCurrentException(method);
    }
}

} // namespace textsearch::server
