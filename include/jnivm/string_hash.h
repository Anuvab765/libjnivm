#pragma once

#include <cstddef>
#include <functional>
#include <string>
#include <string_view>
#include <unordered_map>

namespace jnivm {

// Heterogeneous lookup for the string-keyed maps of jnivm.
//
// Every JNI FindClass answers with a map lookup that only has a `const char*`
// to work with, and a plain std::unordered_map<std::string, ...> builds a
// temporary std::string for that - one heap allocation per class lookup of the
// game.  A transparent hash and comparator let the map be looked up with a
// std::string_view, and therefore with a `const char*`, without building
// anything: the lookup only walks the characters.
struct StringHash {
    using is_transparent = void;
    std::size_t operator()(std::string_view key) const noexcept {
        return std::hash<std::string_view> {}(key);
    }
};

struct StringCompare {
    using is_transparent = void;
    bool operator()(std::string_view a, std::string_view b) const noexcept {
        return a == b;
    }
};

template<class V>
using StringMap = std::unordered_map<std::string, V, StringHash, StringCompare>;

}  // namespace jnivm