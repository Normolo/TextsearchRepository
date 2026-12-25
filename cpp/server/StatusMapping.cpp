#include "StatusMapping.hpp"

#include "textsearch/Exceptions.hpp"

#include <iostream>
#include <string>

namespace textsearch::server {

namespace {

grpc::Status logged(std::string_view method, grpc::StatusCode code, const std::string& message) {
    std::clog << "[server] " << method << " failed: " << message << '\n';
    return {code, message};
}

} // namespace

grpc::Status statusFromCurrentException(std::string_view method) {
    // Most specific first: InvalidQueryError is an InvalidArgumentError,
    // and both are TextSearchErrors.
    try {
        throw;
    } catch (const DocumentNotFoundError& e) {
        return logged(method, grpc::StatusCode::NOT_FOUND, e.what());
    } catch (const InvalidArgumentError& e) {
        return logged(method, grpc::StatusCode::INVALID_ARGUMENT, e.what());
    } catch (const TextSearchError& e) {
        return logged(method, grpc::StatusCode::INTERNAL, e.what());
    } catch (const std::exception& e) {
        return logged(method, grpc::StatusCode::INTERNAL, std::string("unexpected error: ") + e.what());
    } catch (...) {
        return logged(method, grpc::StatusCode::INTERNAL, "unknown error");
    }
}

} // namespace textsearch::server
