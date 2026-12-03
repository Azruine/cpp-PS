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

#include <string>

class Solver {
    std::string program;
    std::string field = "roygbv";
    int32_t to_dist(char chr) const {
        switch (chr) {
            case 'r':
                return 1;
            case 'o':
                return 2;
            case 'y':
                return 3;
            case 'g':
                return 4;
            case 'b':
                return 5;
            case 'v':
                return 6;
            default:
                std::unreachable();
        }
    }
    void read() { cin >> program; }
    void part1() {
        int32_t ret = program[0] == 'r' ? 6 : to_dist(program[0]) - 1;
        size_t n = program.length();
        for (size_t i = 1; i < n; i++) {
            int32_t dist = to_dist(program[i]) - to_dist(program[i - 1]);
            if (dist <= 0) {
                dist += 6;
            }
            ret += dist;
        }
        cout << ret << '\n';
    }
    void part2() {
        std::array<int32_t, 6> freq{};
        for (auto chr : program) {
            freq[to_dist(chr) - 1] += 1;
        }
        int32_t ret = 0;
        // rvbgyo
        for (auto elem : freq) {
            ret += elem * 6;
        }
        for (int32_t i = 1; i < 6; i++) {
            if (freq[i] != 0) {
                ret -= 6 - i;
                break;
            }
        }
        cout << ret;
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
