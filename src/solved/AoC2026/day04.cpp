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
#include <ranges>
#include <string>
#include <vector>

class Solver {
    std::vector<std::string> ba;
    void read() {
        std::string temp;
        while (cin >> temp) {
            ba.emplace_back(temp);
        }
    }
    void part1() {
        int32_t res = 0;
        for (auto& str : ba) {
            size_t max = str.length();
            for (size_t i = 1; i <= max; i++) {
                bool flag = true;
                std::string rep(i, '?');
                for (auto chunk : str | std::views::chunk(i)) {
                    for (size_t j = 0; j < chunk.size(); j++) {
                        if (chunk[j] == '?') {
                            continue;
                        }
                        if (rep[j] != '?' && rep[j] != chunk[j]) {
                            flag = false;
                            break;
                        }
                        rep[j] = chunk[j];
                    }
                }
                if (flag) {
                    res += as<int32_t>(i);
                    break;
                }
            }
        }
        cout << res << '\n';
    }
    void part2() {
        int32_t res = 0;
        std::string str = std::ranges::fold_left(ba, "", std::plus<>());
        size_t max = str.length();
        for (size_t i = 1; i <= max; i++) {
            bool flag = true;
            std::string rep(i, '?');
            for (auto chunk : str | std::views::chunk(i)) {
                for (size_t j = 0; j < chunk.size(); j++) {
                    if (chunk[j] == '?') {
                        continue;
                    }
                    if (rep[j] != '?' && rep[j] != chunk[j]) {
                        flag = false;
                        break;
                    }
                    rep[j] = chunk[j];
                }
            }
            if (flag) {
                res += as<int32_t>(i);
                break;
            }
        }
        cout << res << '\n';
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
