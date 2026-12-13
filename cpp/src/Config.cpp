#include "textsearch/Config.hpp"

#include "textsearch/Exceptions.hpp"
#include "textsearch/TextUtils.hpp"

#include <fstream>
#include <ostream>
#include <utility>

namespace textsearch {

Config::Config(std::filesystem::path baseDir) : baseDir_(std::move(baseDir)) {}

Config Config::fromFile(const std::filesystem::path& path) {
    std::ifstream in(path);
    if (!in) {
        throw ConfigError("cannot open configuration file '" + path.string() + "'");
    }
    auto baseDir = path.has_parent_path() ? path.parent_path() : std::filesystem::path(".");
    return fromStream(in, std::move(baseDir), path.string());
}

Config Config::fromStream(std::istream& is, std::filesystem::path baseDir,
                          const std::string& sourceName) {
    Config config(std::move(baseDir));
    std::string line;
    int lineNumber = 0;
    while (std::getline(is, line)) {
        ++lineNumber;
        const std::string trimmed = text::trim(line);
        if (trimmed.empty() || trimmed.front() == '#' || trimmed.front() == ';') {
            continue;
        }
        const auto eq = trimmed.find('=');
        if (eq == std::string::npos) {
            throw ConfigError(sourceName + ":" + std::to_string(lineNumber) +
                              ": expected 'key = value' but got '" + trimmed + "'");
        }
        std::string key = text::trim(trimmed.substr(0, eq));
        if (key.empty()) {
            throw ConfigError(sourceName + ":" + std::to_string(lineNumber) + ": empty key");
        }
        config.set(std::move(key), text::trim(trimmed.substr(eq + 1)));
    }
    return config;
}

std::string Config::normaliseKey(std::string key) {
    return text::toLower(std::move(key));
}

void Config::set(std::string key, std::string value) {
    values_[normaliseKey(std::move(key))] = std::move(value);
}

bool Config::contains(const std::string& key) const {
    return values_.contains(normaliseKey(key));
}

const std::string& Config::operator[](const std::string& key) const {
    const auto it = values_.find(normaliseKey(key));
    if (it == values_.end()) {
        throw ConfigError("missing required configuration key '" + key + "'");
    }
    return it->second;
}

std::string Config::getString(const std::string& key, const std::string& fallback) const {
    return contains(key) ? (*this)[key] : fallback;
}

bool Config::getBool(const std::string& key, bool fallback) const {
    if (!contains(key)) {
        return fallback;
    }
    const std::string value = text::toLower((*this)[key]);
    if (value == "true" || value == "yes" || value == "on" || value == "1") {
        return true;
    }
    if (value == "false" || value == "no" || value == "off" || value == "0") {
        return false;
    }
    throw ConfigError("configuration key '" + key + "' must be a boolean, got '" + value + "'");
}

long long Config::getInt(const std::string& key, long long fallback) const {
    if (!contains(key)) {
        return fallback;
    }
    const std::string& value = (*this)[key];
    try {
        std::size_t consumed = 0;
        const long long result = std::stoll(value, &consumed);
        if (consumed != value.size()) {
            throw std::invalid_argument("trailing characters");
        }
        return result;
    } catch (const std::logic_error&) { // invalid_argument and out_of_range
        throw ConfigError("configuration key '" + key + "' must be an integer, got '" + value + "'");
    }
}

std::filesystem::path Config::getPath(const std::string& key,
                                      const std::filesystem::path& fallback) const {
    std::filesystem::path path = contains(key) ? std::filesystem::path((*this)[key]) : fallback;
    return path.is_absolute() ? path : (baseDir_ / path).lexically_normal();
}

void Config::print(std::ostream& os) const {
    os << "Config (base dir: " << baseDir_.string() << ")\n";
    for (const auto& [key, value] : values_) {
        os << "  " << key << " = " << value << '\n';
    }
}

} // namespace textsearch
