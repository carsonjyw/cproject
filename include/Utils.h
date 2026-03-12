#pragma once
#include <cstddef>
#include <optional>
#include <utility>

namespace utils {

template <typename Container, typename Predicate>
std::optional<std::size_t> find_index_if(const Container& container, Predicate predicate) {
    for (std::size_t i = 0; i < container.size(); ++i) {
        if (predicate(container[i])) {
            return i;
        }
    }
    return std::nullopt;
}

template <typename Range, typename Predicate>
std::size_t count_if(const Range& range, Predicate predicate) {
    std::size_t count = 0;
    for (const auto& value : range) {
        if (predicate(value)) {
            ++count;
        }
    }
    return count;
}

}
