#pragma once

#include <iosfwd>

namespace textsearch {

/// Anything that can dump a human-readable representation of itself.
/// Paired with the overloaded operator<< below so that every Printable
/// works with `std::cout << obj`.
class Printable {
public:
    virtual ~Printable() = default;
    virtual void print(std::ostream& os) const = 0;

protected:
    Printable() = default;
    Printable(const Printable&) = default;
    Printable(Printable&&) noexcept = default;
    Printable& operator=(const Printable&) = default;
    Printable& operator=(Printable&&) noexcept = default;
};

std::ostream& operator<<(std::ostream& os, const Printable& printable);

/// Objects persisted in a compact binary format (the inverted index).
class BinarySerializable {
public:
    virtual ~BinarySerializable() = default;
    virtual void writeBinary(std::ostream& os) const = 0;
    virtual void readBinary(std::istream& is) = 0;

protected:
    BinarySerializable() = default;
    BinarySerializable(const BinarySerializable&) = default;
    BinarySerializable(BinarySerializable&&) noexcept = default;
    BinarySerializable& operator=(const BinarySerializable&) = default;
    BinarySerializable& operator=(BinarySerializable&&) noexcept = default;
};

/// Objects persisted in a human-readable text format (documents).
class TextSerializable {
public:
    virtual ~TextSerializable() = default;
    virtual void writeText(std::ostream& os) const = 0;
    virtual void readText(std::istream& is) = 0;

protected:
    TextSerializable() = default;
    TextSerializable(const TextSerializable&) = default;
    TextSerializable(TextSerializable&&) noexcept = default;
    TextSerializable& operator=(const TextSerializable&) = default;
    TextSerializable& operator=(TextSerializable&&) noexcept = default;
};

} // namespace textsearch
