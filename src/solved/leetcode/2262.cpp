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
    int64_t appealSum(std::string const& str) {
        size_t n = str.length();
        int64_t ret = 0;
        for (size_t cnt = 1; cnt <= 26; cnt++) {
            std::array<size_t, 26> on = {};
            size_t right = 0;
            size_t diff = 0;
            for (size_t left = 0; left < n; left++) {
                while (right < n && diff < cnt) {
                    if (on[str[right] - 'a'] == 0) {
                        diff += 1;
                    }
                    on[str[right] - 'a'] += 1;
                    right += 1;
                }
                if (diff < cnt) {
                    break;
                }
                ret += n - right + 1;
                on[str[left] - 'a'] -= 1;
                if (on[str[left] - 'a'] == 0) {
                    diff -= 1;
                }
            }
        }
        return ret;
    }
};
