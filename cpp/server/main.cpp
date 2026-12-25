// gRPC server for the text-search service (Task 2).
//
//   textsearch_server [--config FILE] [--address HOST:PORT]
//
// Reads the same configuration file as the library (ranking scheme,
// preprocessing, data directory), listens without TLS, and stops cleanly
// on SIGINT or SIGTERM.

#include "TextSearchServiceImpl.hpp"

#include "textsearch/Exceptions.hpp"
#include "textsearch/TextSearchService.hpp"

#include <grpcpp/ext/proto_server_reflection_plugin.h>
#include <grpcpp/grpcpp.h>

#include <csignal>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <memory>
#include <string>
#include <string_view>

#include <pthread.h>

#ifndef TEXTSEARCH_DEFAULT_CONFIG
#define TEXTSEARCH_DEFAULT_CONFIG "config/textsearch.conf"
#endif

namespace {

struct Options {
    std::filesystem::path config = TEXTSEARCH_DEFAULT_CONFIG;
    std::string address = "0.0.0.0:50051";
};

void printUsage(std::ostream& os) {
    os << "usage: textsearch_server [--config FILE] [--address HOST:PORT]\n"
       << "  --config   configuration file (default: " << TEXTSEARCH_DEFAULT_CONFIG << ")\n"
       << "  --address  address to listen on (default: 0.0.0.0:50051)\n";
}

bool parseArguments(int argc, char** argv, Options& options) {
    for (int i = 1; i < argc; ++i) {
        const std::string_view arg = argv[i];
        if (arg == "--config" && i + 1 < argc) {
            options.config = argv[++i];
        } else if (arg == "--address" && i + 1 < argc) {
            options.address = argv[++i];
        } else if (arg == "--help" || arg == "-h") {
            printUsage(std::cout);
            std::exit(EXIT_SUCCESS);
        } else {
            std::cerr << "unknown or incomplete argument: " << arg << '\n';
            printUsage(std::cerr);
            return false;
        }
    }
    return true;
}

} // namespace

int main(int argc, char** argv) {
    Options options;
    if (!parseArguments(argc, argv, options)) {
        return EXIT_FAILURE;
    }

    // Block the stop signals before gRPC starts its threads, so they inherit
    // the mask and the signals can only be collected by sigwait() below.
    sigset_t stopSignals;
    sigemptyset(&stopSignals);
    sigaddset(&stopSignals, SIGINT);
    sigaddset(&stopSignals, SIGTERM);
    pthread_sigmask(SIG_BLOCK, &stopSignals, nullptr);

    std::unique_ptr<textsearch::TextSearchService> engine;
    try {
        engine = textsearch::TextSearchService::fromConfigFile(options.config);
    } catch (const textsearch::TextSearchError& e) {
        std::cerr << "cannot start: " << e.what() << '\n';
        return EXIT_FAILURE;
    }
    std::clog << "[server] configuration " << options.config.string() << ", ranking "
              << engine->scorer().name() << ", " << engine->documents().liveCount()
              << " live document(s)\n";

    textsearch::server::TextSearchServiceImpl service(std::move(engine));

    // Reflection lets grpcurl list and describe the service without the .proto.
    grpc::reflection::InitProtoReflectionServerBuilderPlugin();

    grpc::ServerBuilder builder;
    int boundPort = 0;
    builder.AddListeningPort(options.address, grpc::InsecureServerCredentials(), &boundPort);
    builder.RegisterService(&service);
    const std::unique_ptr<grpc::Server> server = builder.BuildAndStart();
    if (!server || boundPort == 0) {
        std::cerr << "cannot listen on " << options.address << '\n';
        return EXIT_FAILURE;
    }
    std::clog << "[server] listening on " << options.address << std::endl;

    int signal = 0;
    sigwait(&stopSignals, &signal);
    std::clog << "[server] signal " << signal << " received, shutting down" << std::endl;
    server->Shutdown();
    server->Wait();
    return EXIT_SUCCESS;
}
