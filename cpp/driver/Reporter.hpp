#pragma once

#include "textsearch/Interfaces.hpp"
#include "textsearch/Search.hpp"

#include <exception>
#include <iosfwd>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace driver {

/// Name of the most-derived service exception type, e.g. "InvalidQueryError".
[[nodiscard]] std::string exceptionName(const std::exception& e);

/// Quotes a string for one-line display, escaping newlines and tabs.
[[nodiscard]] std::string quoted(std::string_view s);

/// Writes the test driver's textual output in one uniform layout:
///
///   Step 2: <what is being tested>
///     operation : <function called>
///     input     : <argument> = <value>
///     returns   : <result>          (or: throws : <Exception>: <message>)
///     dump      : <data structure>
///     check     : [PASS] <expectation>
///
/// It also counts checks so every use case ends with a pass/fail summary.
class Reporter {
public:
    explicit Reporter(std::ostream& out);
    Reporter(const Reporter&) = delete;
    Reporter& operator=(const Reporter&) = delete;

    void banner();
    void beginUseCase(std::string_view id, std::string_view title, std::string_view purpose);
    void endUseCase();
    void summary();

    void step(std::string_view description);
    void operation(std::string_view signature);

    template <typename T>
    void input(std::string_view name, const T& value) {
        field("input", std::string(name) + " = " + toString(value));
    }

    template <typename T>
    void returns(const T& value) {
        field("returns", toString(value));
    }
    void returnsNothing();

    void results(const std::vector<textsearch::SearchResult>& results);
    void exception(const std::exception& e);
    void dump(std::string_view title, const textsearch::Printable& object);
    void dumpText(std::string_view title, std::string_view text);
    void note(std::string_view text);

    /// Records and prints an expectation; returns `passed`.
    bool check(std::string_view description, bool passed);

    /// An exception that escaped a use case: reported and counted as a failure.
    void unexpected(const std::exception& e);

    /// Stream handed to the service for its log messages.
    [[nodiscard]] std::ostream& serviceLog() noexcept { return log_; }

    /// Prints (and clears) what the service has logged; returns that text.
    std::string showServiceLog();

    /// The text returned by the most recent showServiceLog().
    [[nodiscard]] const std::string& lastServiceLog() const noexcept { return lastLog_; }

    [[nodiscard]] int checks() const noexcept { return checks_; }
    [[nodiscard]] int failures() const noexcept { return failures_; }

private:
    template <typename T>
    static std::string toString(const T& value) {
        std::ostringstream os;
        os << value;
        return os.str();
    }

    void field(std::string_view label, std::string_view text);
    void block(std::string_view text, std::string_view prefix);

    std::ostream& out_;
    std::ostringstream log_;
    std::string lastLog_;
    std::string useCaseId_;
    int step_ = 0;
    int checks_ = 0;
    int failures_ = 0;
    int useCaseChecks_ = 0;
    int useCaseFailures_ = 0;
};

/// Runs `fn`, expecting it to throw `Expected`; reports the exception and
/// records a check. Returns true if the expected exception was thrown.
template <typename Expected, typename Fn>
bool expectThrows(Reporter& r, std::string_view expectedName, Fn&& fn) {
    const std::string expectation = "throws " + std::string(expectedName);
    try {
        std::forward<Fn>(fn)();
    } catch (const Expected& e) {
        r.exception(e);
        return r.check(expectation, true);
    } catch (const std::exception& e) {
        r.exception(e);
        return r.check(expectation, false);
    }
    r.note("no exception was thrown");
    return r.check(expectation, false);
}

} // namespace driver
