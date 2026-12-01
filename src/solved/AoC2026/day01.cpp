/*==== Copyright 2025 Azruine ====*/

#include <iostream>
#include <utility>

using std::cin, std::cout;

namespace {
inline void fastio() {
    std::ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
}
template <typename To, typename From>
constexpr To as(From&& from) {
    return static_cast<To>(std::forward<From>(from));
}
}  // namespace

#include <algorithm>
#include <unordered_map>
#include <vector>

class Solver {
    std::vector<std::pair<int32_t, int32_t>> new_freq;
    std::unordered_map<int32_t, int32_t> freq;

public:
    void read() {
        int32_t x;
        while (cin >> x) {
            freq[x] += 1;
        }
        for (auto [key, val] : freq) {
            new_freq.emplace_back(val, key);
        }
    }
    void part1() {
        std::ranges::sort(new_freq, std::greater<>());
        int32_t res = 1;
        res *= new_freq[0].second;
        res *= new_freq[1].second;
        res *= new_freq[2].second;
        cout << res << '\n';
    }
    void part2() {
        std::ranges::sort(new_freq);
        int32_t res = 1;
        res *= new_freq[0].second;
        res *= new_freq[1].second;
        res *= new_freq[2].second;
        cout << res;
    }
    void solve() {
        read();
        part1();
        part2();
    }
};

int main() {
    fastio();
    Solver solver;
    solver.solve();
    return 0;
}
