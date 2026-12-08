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

#include <algorithm>
#include <vector>

class Solution {
public:
    int32_t minimumAverageDifference(std::vector<int32_t>& nums) {
        int64_t suf = std::ranges::fold_left(nums, 0L, std::plus<>());
        int64_t pre = 0;
        int64_t min = 0x7fffffffffffffff;
        size_t n = nums.size();
        size_t min_idx = n;
        for (auto i : _iota(n)) {
            pre += nums[i];
            suf -= nums[i];
            auto avg = pre / as<int64_t>(i + 1);
            if (i != n - 1) {
                avg -= suf / as<int64_t>(n - i - 1);
            }
            if (min > std::abs(avg)) {
                min_idx = i;
                min = std::min(min, std::abs(avg));
            }
            // min = std::min(min, std::abs(avg));
        }
        return as<int32_t>(min_idx);
    }
};

