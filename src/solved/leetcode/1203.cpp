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

#include <queue>
#include <vector>

class Solution {
    std::vector<int32_t> khan(std::vector<std::vector<int32_t>>& adj_list,
                              std::vector<int32_t>& inc_list) {
        std::vector<int32_t> ret;
        std::queue<int32_t> que;
        for (auto [i, inc] : inc_list | std::views::enumerate) {
            if (inc == 0) {
                que.emplace(i);
            }
        }
        while (!que.empty()) {
            auto cur = que.front();
            que.pop();
            ret.emplace_back(cur);
            for (auto next : adj_list[cur]) {
                inc_list[next] -= 1;
                if (inc_list[next] == 0) {
                    que.emplace(next);
                }
            }
        }
        if (ret.size() != inc_list.size()) {
            return {};
        }
        return ret;
    }

public:
    std::vector<int32_t> sortItems(
        int32_t n, int32_t m, std::vector<int32_t>& group,
        std::vector<std::vector<int32_t>>& beforeItems) {
        for (auto& g : group) {
            if (g == -1) {
                g = m++;
            }
        }
        std::vector<std::vector<int32_t>> adj_list(n);
        std::vector<int32_t> inc_list(n, 0);
        std::vector<std::vector<int32_t>> g_adj_list(m);
        std::vector<int32_t> g_inc_list(m, 0);
        for (auto [i, prev_list] : beforeItems | std::views::enumerate) {
            for (auto prev : prev_list) {
                adj_list[prev].emplace_back(i);
                inc_list[i] += 1;
                if (group[prev] != group[i]) {
                    g_adj_list[group[prev]].emplace_back(group[i]);
                    g_inc_list[group[i]] += 1;
                }
            }
        }
        auto item_order = khan(adj_list, inc_list);
        auto group_order = khan(g_adj_list, g_inc_list);
        if (item_order.empty() || group_order.empty()) {
            return {};
        }
        std::vector<std::vector<int32_t>> items(m);
        for (auto item : item_order) {
            items[group[item]].emplace_back(item);
        }
        std::vector<int32_t> ret;
        for (auto g : group_order) {
            // ret.append(items[g]);
            ret.insert(ret.end(), items[g].begin(), items[g].end());
        }
        return ret;
    }
};
