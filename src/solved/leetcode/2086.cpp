/*==== Copyright 2025 Azruine ====*/

#include <ranges>
#include <utility>

namespace {
template <typename To, typename From>
constexpr To as(From&& from) {
    return static_cast<To>(std::forward<From>(from));
}
struct Range {
    template <typename Sentinel>
    constexpr auto operator()(Sentinel sentinel) const noexcept {
        return std::views::iota(static_cast<Sentinel>(0), sentinel);
    }
    template <typename Start, typename Sentinel>
    constexpr auto operator()(Start start, Sentinel sentinel) const noexcept {
        return std::views::iota(start, sentinel);
    }
    template <typename Start, typename Sentinel, typename Step>
    constexpr auto operator()(Start start, Sentinel sentinel,
                              Step step) const noexcept {
        return std::views::iota(start, sentinel) | std::views::stride(step);
    }
};
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-variable"
constexpr Range _iota{};
#pragma GCC diagnostic pop
}  // namespace

#include <string>

class Solution {
public:
    int32_t minimumBuckets(std::string& hamsters) {
        int32_t ret = 0;
        size_t n = hamsters.length();
        for (size_t i = 0; i < n;) {
            if (hamsters[i] == '.' || hamsters[i] == 'F') {
                i += 1;
                continue;
            }
            // check left and right
            if (i > 0 && hamsters[i - 1] == 'F') {
                // good to go
                i += 1;
                continue;
            }
            if (i < n - 1 && hamsters[i + 1] == 'F') {
                // good to go
                i += 1;
                continue;
            }

            // try right
            if (i < n - 1 && hamsters[i + 1] == '.') {
                ret += 1;
                hamsters[i + 1] = 'F';
                continue;
            }
            // try left
            if (i > 0 && hamsters[i - 1] == '.') {
                ret += 1;
                hamsters[i - 1] = 'F';
                continue;
            }
            // hungry
            return -1;
        }
        return ret;
    }
};
