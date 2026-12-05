/*==== Copyright 2025 Azruine ====*/

#include <algorithm>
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

/*
[*6] [1->9] [9] [3] [0->4] [oct] [bksp] [/3] [*5]
*/

#include <unordered_set>
#include <vector>

class Solver {
    std::unordered_set<int32_t> map;
    std::unordered_set<int32_t> depth1;
    std::unordered_set<int32_t> depth2;
    std::unordered_set<int32_t> depth3;
    std::unordered_set<std::string> str_map;

    void part1() {
        struct Num {
            std::string val;
            size_t depth = 0;
        };
        std::vector<Num> stk;
        auto insert = [&](auto val, auto dep) {
            stk.emplace_back(val, dep);
            str_map.insert(val);
        };
        insert("0", 0);
        while (!stk.empty()) {
            auto [cur_val, cur_dep] = stk.back();
            stk.pop_back();
            if (cur_dep == 3) {
                continue;
            }
            // if (str_map.contains(cur_val)) {
            //     continue;
            // }
            // *6
            auto val = std::stoi(cur_val);
            val *= 6;
            insert(std::to_string(val), cur_dep + 1);
            // 1 -> 9
            auto next_val = cur_val;
            for (auto& chr : next_val) {
                if (chr == '1') {
                    chr = '9';
                };
            }
            insert(next_val, cur_dep + 1);
            // 9
            insert(std::to_string(std::stoi(cur_val) * 10 + 9), cur_dep + 1);
            // 3
            insert(std::to_string(std::stoi(cur_val) * 10 + 3), cur_dep + 1);
            // 0 -> 4
            next_val = cur_val;
            for (auto& chr : next_val) {
                if (chr == '0') {
                    chr = '4';
                };
            }
            insert(next_val, cur_dep + 1);
            // oct
            next_val = "";
            val = std::stoi(cur_val);
            do {
                next_val += as<char>((val % 8)) + '0';
                val /= 8;
            } while (val > 0);
            std::ranges::reverse(next_val);
            insert(next_val, cur_dep + 1);
            // bksp
            if (cur_val.length() > 1) {
                insert(std::to_string(std::stoi(cur_val) / 10), cur_dep + 1);
            }
            // /3
            val = std::stoi(cur_val);
            val /= 3;
            insert(std::to_string(val), cur_dep + 1);
            // *5
            val = std::stoi(cur_val);
            val *= 5;
            insert(std::to_string(val), cur_dep + 1);
        }
        int32_t ret = 0;
        for (auto const& str : str_map) {
            if (str.empty()) {
                continue;
            }
            ret += std::stoi(str);
        }
        cout << ret << '\n';
    }
    void part2() {
        str_map.clear();
        struct Num {
            std::string val;
            size_t depth = 0;
        };
        std::vector<Num> stk;
        auto insert = [&](std::string val, auto dep) {
            if (val.length() > 4) {
                return;
            }
            if (str_map.contains(val)) {
                return;
            }
            stk.emplace_back(val, dep);
            str_map.insert(val);
        };
        insert("0", 0);
        while (!stk.empty()) {
            auto [cur_val, cur_dep] = stk.back();
            stk.pop_back();
            // if (cur_dep == 3) {
            //     continue;
            // }
            // if (str_map.contains(cur_val)) {
            //     continue;
            // }
            // *6
            auto val = std::stoi(cur_val);
            val *= 6;
            insert(std::to_string(val), cur_dep + 1);
            // 1 -> 9
            auto next_val = cur_val;
            for (auto& chr : next_val) {
                if (chr == '1') {
                    chr = '9';
                };
            }
            insert(next_val, cur_dep + 1);
            // 9
            insert(std::to_string(std::stoi(cur_val) * 10 + 9), cur_dep + 1);
            // 3
            insert(std::to_string(std::stoi(cur_val) * 10 + 3), cur_dep + 1);
            // 0 -> 4
            next_val = cur_val;
            for (auto& chr : next_val) {
                if (chr == '0') {
                    chr = '4';
                };
            }
            insert(next_val, cur_dep + 1);
            // oct
            next_val = "";
            val = std::stoi(cur_val);
            do {
                next_val += as<char>((val % 8)) + '0';
                val /= 8;
            } while (val > 0);
            std::ranges::reverse(next_val);
            insert(next_val, cur_dep + 1);
            // bksp
            if (cur_val.length() > 1) {
                insert(std::to_string(std::stoi(cur_val) / 10), cur_dep + 1);
            }
            // /3
            val = std::stoi(cur_val);
            val /= 3;
            insert(std::to_string(val), cur_dep + 1);
            // *5
            val = std::stoi(cur_val);
            val *= 5;
            insert(std::to_string(val), cur_dep + 1);
        }
        int32_t ret = 0;
        for (auto const& str : str_map) {
            if (str.empty()) {
                continue;
            }
            ret += std::stoi(str);
        }
        cout << ret;
    }

public:
    void solve() {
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
