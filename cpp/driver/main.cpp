// Task 1c: use-case test driver for the C++ text-search service.
//
// Usage: textsearch_driver [--work-dir DIR] [--resources DIR] [--list] [all | UC01 UC02 ...]
//
// Each selected use case runs against a fresh data directory inside the work
// directory and prints the operations, inputs, results, exceptions and data
// structure dumps to standard output. The exit status is 0 only if every
// check passed.

#include "Reporter.hpp"
#include "UseCases.hpp"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

#ifndef TEXTSEARCH_RESOURCE_DIR
#define TEXTSEARCH_RESOURCE_DIR "resources"
#endif
#ifndef TEXTSEARCH_DEFAULT_WORK_DIR
#define TEXTSEARCH_DEFAULT_WORK_DIR "driver-work"
#endif

namespace fs = std::filesystem;

namespace {

void usage(std::ostream& os) {
    os << "usage: textsearch_driver [--work-dir DIR] [--resources DIR] [--list] "
          "[all | UC01 UC02 ...]\n"
          "  --work-dir DIR   scratch directory for data (default: " TEXTSEARCH_DEFAULT_WORK_DIR ")\n"
          "  --resources DIR  directory holding stopwords_en.txt\n"
          "  --list           print the use-case ids and names, then exit\n";
}

std::string toUpper(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    return s;
}

std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return s;
}

} // namespace

int main(int argc, char** argv) {
    fs::path workDir = TEXTSEARCH_DEFAULT_WORK_DIR;
    fs::path resourceDir = TEXTSEARCH_RESOURCE_DIR;
    std::vector<std::string> requested;
    bool listOnly = false;

    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--work-dir" && i + 1 < argc) {
            workDir = argv[++i];
        } else if (arg == "--resources" && i + 1 < argc) {
            resourceDir = argv[++i];
        } else if (arg == "--list") {
            listOnly = true;
        } else if (arg == "-h" || arg == "--help") {
            usage(std::cout);
            return 0;
        } else if (arg.starts_with("-")) {
            std::cerr << "unknown option '" << arg << "'\n";
            usage(std::cerr);
            return 2;
        } else {
            requested.push_back(toUpper(arg));
        }
    }

    const auto& all = driver::useCases();
    if (listOnly) {
        for (const auto& useCase : all) {
            std::cout << useCase.id << ' ' << useCase.slug << '\n';
        }
        return 0;
    }

    std::vector<const driver::UseCase*> selected;
    if (requested.empty() || (requested.size() == 1 && requested.front() == "ALL")) {
        for (const auto& useCase : all) {
            selected.push_back(&useCase);
        }
    } else {
        for (const std::string& id : requested) {
            const auto it = std::find_if(all.begin(), all.end(),
                                         [&id](const auto& useCase) { return useCase.id == id; });
            if (it == all.end()) {
                std::cerr << "unknown use case '" << id << "' (try --list)\n";
                return 2;
            }
            selected.push_back(&*it);
        }
    }

    try {
        workDir = fs::absolute(workDir);
        resourceDir = fs::absolute(resourceDir);
        fs::create_directories(workDir);
        fs::copy_file(resourceDir / "stopwords_en.txt", workDir / "stopwords_en.txt",
                      fs::copy_options::overwrite_existing);
        fs::current_path(workDir);
    } catch (const fs::filesystem_error& e) {
        std::cerr << "cannot prepare the work directory: " << e.what() << '\n';
        return 2;
    }

    driver::Reporter reporter(std::cout);
    reporter.banner();
    for (const driver::UseCase* useCase : selected) {
        fs::remove_all(toLower(std::string(useCase->id))); // fresh data for every run
        reporter.beginUseCase(useCase->id, useCase->title, useCase->purpose);
        try {
            useCase->run(reporter);
        } catch (const std::exception& e) {
            reporter.unexpected(e);
        }
        reporter.endUseCase();
    }
    if (selected.size() > 1) {
        reporter.summary();
    }
    return reporter.failures() == 0 ? 0 : 1;
}
