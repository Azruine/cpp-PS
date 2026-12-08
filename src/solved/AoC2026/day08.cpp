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

#include <cmath>
#include <ranges>

class Solver {
    std::string input;
    size_t start, length;
    void read() {
        std::string temp;
        cin >> temp >> input;
        cin >> temp >> temp >> start;
        cin >> temp >> temp >> length;
    }
    void part1() {
        std::string full = input;
        size_t cur = 0;
        size_t tok_len = 1;
        while (full.length() < start + length) {
            full.append_range(full.substr(cur, tok_len) | std::views::reverse);
            cur += 1;
            tok_len += 1;
        }
        std::cout << full.substr(start - 1, length) << '\n';
    }
    void part2() {
        // std::string full = input;
        // size_t cur = 0;
        // size_t tok_len = 1;
        // // 100000000000000
        // // 램내놔라
        // start += 100'000'000'000'000;
        // while (full.length() < start + length) {
        //     full.append_range(full.substr(cur, tok_len) | std::views::reverse);
        //     cur += 1;
        //     tok_len += 1;
        // }
        // std::cout << full.substr(start - 1, length) << '\n';
        std::string res(length, ' ');
        start += 100'000'000'000'000;
        for (size_t i = 0; i < length; i++) {
            size_t pos = start + i;
            while (pos > input.size()) {
                auto n = as<size_t>(std::ceil(
                    (std::sqrt(1 + (8 * (pos - input.size()))) - 1) / 2));
                pos = n + (n * (n + 1) / 2) + input.size() - pos;
            }
            res[i] = input[pos - 1];
        }
        cout << res;
    }

public:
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
