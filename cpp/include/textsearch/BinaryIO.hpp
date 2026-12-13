#pragma once

#include "textsearch/Exceptions.hpp"

#include <cstdint>
#include <istream>
#include <ostream>
#include <string>
#include <string_view>
#include <type_traits>

/// Helpers for the binary index format. Values are written as fixed-width
/// integers in host byte order (the index is a local cache, not an
/// interchange format) and every failure surfaces as a PersistenceError.
namespace textsearch::binio {

template <typename T>
    requires std::is_trivially_copyable_v<T>
void write(std::ostream& os, const T& value) {
    os.write(reinterpret_cast<const char*>(&value), sizeof(T));
    if (!os) {
        throw PersistenceError("binary write failed");
    }
}

template <typename T>
    requires std::is_trivially_copyable_v<T>
T read(std::istream& is) {
    T value{};
    is.read(reinterpret_cast<char*>(&value), sizeof(T));
    if (!is) {
        throw PersistenceError("unexpected end of binary data");
    }
    return value;
}

inline void writeString(std::ostream& os, std::string_view s) {
    write<std::uint32_t>(os, static_cast<std::uint32_t>(s.size()));
    os.write(s.data(), static_cast<std::streamsize>(s.size()));
    if (!os) {
        throw PersistenceError("binary write failed");
    }
}

inline std::string readString(std::istream& is, std::uint32_t maxLength = 1U << 20) {
    const auto length = read<std::uint32_t>(is);
    if (length > maxLength) {
        throw PersistenceError("corrupt binary data: string length " + std::to_string(length));
    }
    std::string s(length, '\0');
    is.read(s.data(), static_cast<std::streamsize>(length));
    if (!is) {
        throw PersistenceError("unexpected end of binary data");
    }
    return s;
}

} // namespace textsearch::binio
