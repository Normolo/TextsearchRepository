#pragma once

#include <string_view>
#include <vector>

namespace driver {

class Reporter;

/// One use case of the test driver: a routine invoked from main() that
/// exercises a group of related service functions.
struct UseCase {
    std::string_view id;      // e.g. "UC03"
    std::string_view slug;    // used in the dump file name
    std::string_view title;
    std::string_view purpose;
    void (*run)(Reporter&);
};

/// All use cases, in execution order.
[[nodiscard]] const std::vector<UseCase>& useCases();

} // namespace driver
