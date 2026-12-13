#include "textsearch/Stemmer.hpp"

#include "textsearch/Exceptions.hpp"

#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <memory>
#include <string_view>
#include <unordered_set>
#include <utility>

#include <sys/wait.h>
#include <unistd.h>

namespace textsearch {

namespace {

/// Quotes an argument for /bin/sh.
std::string shellQuote(std::string_view s) {
    std::string quoted = "'";
    for (const char c : s) {
        if (c == '\'') {
            quoted += "'\\''";
        } else {
            quoted += c;
        }
    }
    quoted += '\'';
    return quoted;
}

/// RAII temporary file: created securely with mkstemp, removed on scope exit.
class TemporaryFile {
public:
    TemporaryFile() {
        std::string pattern =
            (std::filesystem::temp_directory_path() / "textsearch-stem-XXXXXX").string();
        const int fd = ::mkstemp(pattern.data());
        if (fd < 0) {
            throw StemmerError("cannot create temporary file for stemwords input");
        }
        ::close(fd);
        path_ = std::move(pattern);
    }
    TemporaryFile(const TemporaryFile&) = delete;
    TemporaryFile& operator=(const TemporaryFile&) = delete;
    ~TemporaryFile() {
        std::error_code ignored;
        std::filesystem::remove(path_, ignored);
    }

    [[nodiscard]] const std::string& path() const noexcept { return path_; }

private:
    std::string path_;
};

struct PipeCloser {
    void operator()(FILE* pipe) const noexcept { ::pclose(pipe); }
};
using PipeHandle = std::unique_ptr<FILE, PipeCloser>;

} // namespace

StemwordsStemmer::StemwordsStemmer(std::string executable, std::string language)
    : executable_(std::move(executable)), language_(std::move(language)) {}

std::string StemwordsStemmer::name() const {
    return "stemwords(" + language_ + ")";
}

void StemwordsStemmer::checkAvailable() {
    (void)runStemwords({"running"});
}

Tokens StemwordsStemmer::stem(Tokens words) {
    // Collect the distinct words not yet cached and stem them in one run.
    Tokens misses;
    std::unordered_set<std::string> seen;
    for (const std::string& word : words) {
        if (!cache_.contains(word) && seen.insert(word).second) {
            misses.push_back(word);
        }
    }
    if (!misses.empty()) {
        Tokens stems = runStemwords(misses);
        for (std::size_t i = 0; i < misses.size(); ++i) {
            cache_.emplace(std::move(misses[i]), std::move(stems[i]));
        }
    }
    for (std::string& word : words) {
        word = cache_.at(word);
    }
    return words; // implicitly moved
}

Tokens StemwordsStemmer::runStemwords(const Tokens& words) const {
    TemporaryFile input;
    {
        std::ofstream out(input.path());
        for (const std::string& word : words) {
            out << word << '\n';
        }
        if (!out) {
            throw StemmerError("cannot write stemwords input file");
        }
    }

    const std::string command = shellQuote(executable_) + " -l " + shellQuote(language_) +
                                " -i " + shellQuote(input.path()) + " 2>/dev/null";
    PipeHandle pipe(::popen(command.c_str(), "r"));
    if (!pipe) {
        throw StemmerError("cannot start '" + executable_ + "'");
    }

    Tokens stems;
    stems.reserve(words.size());
    std::string current;
    for (int c = std::fgetc(pipe.get()); c != EOF; c = std::fgetc(pipe.get())) {
        if (c == '\n') {
            stems.push_back(std::move(current));
            current.clear();
        } else {
            current.push_back(static_cast<char>(c));
        }
    }
    if (!current.empty()) {
        stems.push_back(std::move(current));
    }

    const int status = ::pclose(pipe.release());
    if (status == -1 || !WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        const int code = (status != -1 && WIFEXITED(status)) ? WEXITSTATUS(status) : -1;
        std::string message = "'" + executable_ + "' failed (exit status " +
                              std::to_string(code) + ")";
        if (code == 127) {
            message += "; is it installed? (sudo apt install libstemmer-tools)";
        }
        throw StemmerError(message);
    }
    if (stems.size() != words.size()) {
        throw StemmerError("stemwords returned " + std::to_string(stems.size()) + " stem(s) for " +
                           std::to_string(words.size()) + " word(s)");
    }
    return stems;
}

} // namespace textsearch
