#include "Reporter.hpp"

#include "textsearch/Exceptions.hpp"

#include <iomanip>
#include <ostream>

namespace driver {

namespace {

constexpr std::string_view kRule =
    "================================================================================";
constexpr std::size_t kLabelWidth = 9;

std::string stripTrailingNewlines(std::string s) {
    while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) {
        s.pop_back();
    }
    return s;
}

} // namespace

std::string exceptionName(const std::exception& e) {
    using namespace textsearch;
    // Most-derived types first.
    if (dynamic_cast<const InvalidQueryError*>(&e) != nullptr) return "InvalidQueryError";
    if (dynamic_cast<const InvalidArgumentError*>(&e) != nullptr) return "InvalidArgumentError";
    if (dynamic_cast<const DocumentNotFoundError*>(&e) != nullptr) return "DocumentNotFoundError";
    if (dynamic_cast<const IndexMismatchError*>(&e) != nullptr) return "IndexMismatchError";
    if (dynamic_cast<const PersistenceError*>(&e) != nullptr) return "PersistenceError";
    if (dynamic_cast<const ConfigError*>(&e) != nullptr) return "ConfigError";
    if (dynamic_cast<const StemmerError*>(&e) != nullptr) return "StemmerError";
    if (dynamic_cast<const TextSearchError*>(&e) != nullptr) return "TextSearchError";
    return "std::exception";
}

std::string quoted(std::string_view s) {
    std::string out = "\"";
    for (const char c : s) {
        switch (c) {
        case '\n': out += "\\n"; break;
        case '\t': out += "\\t"; break;
        case '\r': out += "\\r"; break;
        case '"': out += "\\\""; break;
        case '\\': out += "\\\\"; break;
        default: out += c;
        }
    }
    return out + "\"";
}

Reporter::Reporter(std::ostream& out) : out_(out) {}

void Reporter::banner() {
    out_ << "CPS2004 Text Search Service - Task 1c use-case test driver\n"
         << "Language: C++ (__cplusplus = " << __cplusplus << ")";
#if defined(__clang__)
    out_ << ", compiler: " << __VERSION__; // already starts with "Clang"
#elif defined(__GNUC__)
    out_ << ", compiler: g++ " << __VERSION__;
#endif
    out_ << "\nPaths are relative to the driver's work directory; every use case starts "
            "from an empty data directory.\n";
}

void Reporter::beginUseCase(std::string_view id, std::string_view title,
                            std::string_view purpose) {
    useCaseId_ = std::string(id);
    step_ = 0;
    useCaseChecks_ = 0;
    useCaseFailures_ = 0;
    out_ << '\n' << kRule << '\n' << id << "  " << title << '\n' << kRule << '\n'
         << "Purpose: " << purpose << '\n';
}

void Reporter::endUseCase() {
    out_ << '\n'
         << useCaseId_ << " result: " << useCaseChecks_ << " check(s), "
         << (useCaseChecks_ - useCaseFailures_) << " passed, " << useCaseFailures_
         << " failed\n";
}

void Reporter::summary() {
    out_ << '\n'
         << kRule << '\n'
         << "TOTAL: " << checks_ << " check(s), " << (checks_ - failures_) << " passed, "
         << failures_ << " failed\n";
}

void Reporter::step(std::string_view description) {
    ++step_;
    const std::string heading = "Step " + std::to_string(step_) + ": " + std::string(description);
    out_ << '\n' << heading << '\n' << std::string(heading.size(), '-') << '\n';
}

void Reporter::operation(std::string_view signature) {
    field("operation", signature);
}

void Reporter::returnsNothing() {
    field("returns", "(void)");
}

void Reporter::results(const std::vector<textsearch::SearchResult>& results) {
    std::ostringstream os;
    os << results.size() << " result(s)";
    for (const auto& result : results) {
        os << '\n' << result;
    }
    field("returns", os.str());
}

void Reporter::exception(const std::exception& e) {
    field("throws", exceptionName(e) + ": " + e.what());
}

void Reporter::dump(std::string_view title, const textsearch::Printable& object) {
    field("dump", title);
    std::ostringstream os;
    os << object;
    block(stripTrailingNewlines(os.str()), "      ");
}

void Reporter::dumpText(std::string_view title, std::string_view text) {
    field("dump", title);
    block(stripTrailingNewlines(std::string(text)), "      | ");
}

void Reporter::note(std::string_view text) {
    field("note", text);
}

bool Reporter::check(std::string_view description, bool passed) {
    ++checks_;
    ++useCaseChecks_;
    if (!passed) {
        ++failures_;
        ++useCaseFailures_;
    }
    field("check", std::string(passed ? "[PASS] " : "[FAIL] ") + std::string(description));
    return passed;
}

void Reporter::unexpected(const std::exception& e) {
    ++checks_;
    ++useCaseChecks_;
    ++failures_;
    ++useCaseFailures_;
    showServiceLog();
    field("UNEXPECTED", exceptionName(e) + ": " + e.what());
}

std::string Reporter::showServiceLog() {
    std::string text = log_.str();
    log_.str("");
    log_.clear();
    lastLog_ = text;
    if (!text.empty()) {
        field("log", stripTrailingNewlines(text));
    }
    return text;
}

void Reporter::field(std::string_view label, std::string_view text) {
    const std::string indent(2 + kLabelWidth + 3, ' ');
    out_ << "  " << std::left << std::setw(static_cast<int>(kLabelWidth)) << label << std::right
         << " : ";
    std::size_t start = 0;
    bool first = true;
    while (true) {
        const std::size_t end = text.find('\n', start);
        out_ << (first ? "" : indent) << text.substr(start, end - start) << '\n';
        first = false;
        if (end == std::string_view::npos) {
            break;
        }
        start = end + 1;
    }
}

void Reporter::block(std::string_view text, std::string_view prefix) {
    if (text.empty()) {
        out_ << prefix << "(empty)\n";
        return;
    }
    std::size_t start = 0;
    while (start <= text.size()) {
        const std::size_t end = text.find('\n', start);
        out_ << prefix << text.substr(start, end - start) << '\n';
        if (end == std::string_view::npos) {
            break;
        }
        start = end + 1;
    }
}

} // namespace driver
