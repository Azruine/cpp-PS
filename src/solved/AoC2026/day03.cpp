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

#include <ranges>
#include <string>
#include <vector>

class Solver {
    std::vector<std::string> grid;
    void read() {
        std::string temp;
        while (cin >> temp) {
            grid.emplace_back(std::move(temp));
        }
    }
    void part1() {
        size_t rows = grid.size();
        size_t cols = grid[0].size();
        int32_t cnt = 0;
        for (auto row : std::views::iota(0UL, rows)) {
            for (auto col : std::views::iota(0UL, cols)) {
                if (grid[row][col] == '.') {
                    continue;
                }
                for (auto len :
                     std::views::iota(1UL, std::min(rows - row, cols - col))) {
                    if (grid[row][col + len] == '#'
                        && grid[row + len][col] == '#'
                        && grid[row + len][col + len] == '#') {
                        cnt += 1;
                    }
                }
                // for (auto next_row : std::views::iota(row + 1, rows)) {
                //     for (auto next_col : std::views::iota(col + 1, cols)) {
                //         if (grid[row][next_col] == '#'
                //             && grid[next_row][col] == '#'
                //             && grid[next_row][next_col] == '#') {
                //             cnt += 1;
                //         }
                //     }
                // }
            }
        }
        cout << cnt << '\n';
    }
    void part2() {
        size_t rows = grid.size();
        size_t cols = grid[0].size();
        int32_t cnt = 0;
        for (auto row : std::views::iota(0UL, rows)) {
            for (auto col : std::views::iota(0UL, cols)) {
                // if (grid[row][col] == '.') {
                //     continue;
                // }
                for (auto dr :
                     std::views::iota(1UL, std::min(rows - row, cols - col))) {
                    for (auto dc : std::views::iota(0UL, dr)) {
                        if (grid[row][col + dc] == '#'
                            && grid[row + dc][col + dr] == '#'
                            && grid[row + dr][col + dr - dc] == '#'
                            && grid[row + dr - dc][col] == '#') {
                            cnt += 1;
                        }
                    }
                }
                // for (auto len :
                //      std::views::iota(1UL, std::min(rows - row, cols - col)))
                //      {
                //     if (grid[row][col + len] == '#'
                //         && grid[row + len][col] == '#'
                //         && grid[row + len][col + len] == '#') {
                //         cnt += 1;
                //     }
                // }
                // for (auto next_row : std::views::iota(row + 1, rows)) {
                //     for (auto next_col : std::views::iota(col + 1, cols)) {
                //         if (grid[row][next_col] == '#'
                //             && grid[next_row][col] == '#'
                //             && grid[next_row][next_col] == '#') {
                //             cnt += 1;
                //         }
                //     }
                // }
            }
        }
        cout << cnt;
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
