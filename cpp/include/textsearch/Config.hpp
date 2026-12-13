#pragma once

#include "textsearch/Interfaces.hpp"

#include <filesystem>
#include <iosfwd>
#include <map>
#include <string>

namespace textsearch {

/// Key/value configuration read at startup.
///
/// File format: one `key = value` per line; blank lines and lines starting
/// with '#' or ';' are ignored. Keys are case-insensitive. Relative paths
/// are resolved against the directory containing the configuration file.
class Config final : public Printable {
public:
    Config() = default;
    explicit Config(std::filesystem::path baseDir);

    static Config fromFile(const std::filesystem::path& path);
    static Config fromStream(std::istream& is, std::filesystem::path baseDir = ".",
                             const std::string& sourceName = "<stream>");

    void set(std::string key, std::string value);
    [[nodiscard]] bool contains(const std::string& key) const;

    /// Required value; throws ConfigError if the key is absent.
    const std::string& operator[](const std::string& key) const;

    [[nodiscard]] std::string getString(const std::string& key, const std::string& fallback) const;
    [[nodiscard]] bool getBool(const std::string& key, bool fallback) const;
    [[nodiscard]] long long getInt(const std::string& key, long long fallback) const;
    [[nodiscard]] std::filesystem::path getPath(const std::string& key,
                                                const std::filesystem::path& fallback) const;

    [[nodiscard]] const std::filesystem::path& baseDir() const noexcept { return baseDir_; }

    void print(std::ostream& os) const override;

private:
    static std::string normaliseKey(std::string key);

    std::filesystem::path baseDir_ = ".";
    std::map<std::string, std::string> values_;
};

} // namespace textsearch
