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

#include <queue>
#include <ranges>
#include <string>
#include <unordered_map>
#include <vector>

class Solver {
    std::vector<std::vector<std::string>> grids;
    void read() {
        std::string temp;
        std::vector<std::string> grid;
        while (std::getline(cin, temp)) {
            if (temp.empty()) {
                grids.emplace_back(std::move(grid));
                grid.clear();
                continue;
            }
            grid.emplace_back(std::move(temp));
        }
        grids.emplace_back(std::move(grid));
    }
    void part1() {
        int64_t res = 1;
        for (auto const& grid : grids) {
            size_t rows = grid.size();
            size_t cols = grid[0].size();
            std::queue<std::pair<size_t, size_t>> que;
            std::vector dist(rows, std::vector(cols, -1));
            std::vector<std::pair<size_t, size_t>> ends;
            for (auto row : std::views::iota(0UL, rows)) {
                for (auto col : std::views::iota(0UL, cols)) {
                    if (grid[row][col] == 'S') {
                        que.emplace(row, col);
                        dist[row][col] = 0;
                    }
                    if (grid[row][col] == '@') {
                        ends.emplace_back(row, col);
                    }
                }
            }
            while (!que.empty()) {
                auto [cur_row, cur_col] = que.front();
                que.pop();
                for (auto [next_row, next_col] : {
                         std::pair{cur_row + 1, cur_col},
                         {cur_row - 1, cur_col},
                         {cur_row, cur_col + 1},
                         {cur_row, cur_col - 1},
                     }) {
                    if (next_row >= rows || next_col >= cols) {
                        continue;
                    }
                    if (dist[next_row][next_col] != -1) {
                        continue;
                    }
                    if (grid[next_row][next_col] != '.'
                        && grid[next_row][next_col] != '@') {
                        continue;
                    }
                    dist[next_row][next_col] = dist[cur_row][cur_col] + 1;
                    que.emplace(next_row, next_col);
                }
            }
            int64_t block = 0;
            for (auto [row, col] : ends) {
                block += dist[row][col];
            }
            res *= block;
        }
        cout << res << '\n';
    }
    void part2() {
        int64_t res = 1;
        for (auto const& grid : grids) {
            size_t rows = grid.size();
            size_t cols = grid[0].size();
            std::string start;
            std::queue<std::pair<size_t, size_t>> que;
            std::vector dist(rows, std::vector(cols, -1));
            std::vector<std::pair<size_t, size_t>> ends;
            for (auto row : std::views::iota(0UL, rows)) {
                for (auto col : std::views::iota(0UL, cols)) {
                    if (grid[row][col] == 'S') {
                        que.emplace(row, col);
                        dist[row][col] = 0;
                    }
                    if (grid[row][col] == '@') {
                        ends.emplace_back(row, col);
                        start += as<char>(row);
                        start += as<char>(col);
                    }
                }
            }
            while (!que.empty()) {
                auto [cur_row, cur_col] = que.front();
                que.pop();
                for (auto [next_row, next_col] : {
                         std::pair{cur_row + 1, cur_col},
                         {cur_row - 1, cur_col},
                         {cur_row, cur_col + 1},
                         {cur_row, cur_col - 1},
                     }) {
                    if (next_row >= rows || next_col >= cols) {
                        continue;
                    }
                    if (dist[next_row][next_col] != -1) {
                        continue;
                    }
                    if (grid[next_row][next_col] != '.'
                        && grid[next_row][next_col] != '@') {
                        continue;
                    }
                    dist[next_row][next_col] = dist[cur_row][cur_col] + 1;
                    que.emplace(next_row, next_col);
                }
            }
            std::unordered_map<std::string, int32_t> map;
            struct State {
                int32_t dist = 0;
                int32_t max_dist = 0;
                std::string key;
                bool operator<(State const& other) const {
                    return dist + max_dist > other.dist + other.max_dist;
                }
            };
            auto h = [&](std::string const& str) {
                int32_t ret = 0;
                for (auto [row, col] :
                     str | std::views::adjacent<2> | std::views::stride(2)) {
                    ret = std::max(ret, dist[row][col]);
                }
                return ret;
            };
            std::priority_queue<State> pq;
            map[start] = 0;
            pq.emplace(0, h(start), start);
            while (!pq.empty()) {
                auto [f, g, key] = pq.top();
                pq.pop();
                if (f > map[key]) {
                    continue;
                }
                if (g == 0) {
                    res *= f;
                    break;
                }
                for (auto [d_row, d_col] : {
                         std::pair{1, 0},
                         {-1, 0},
                         {0, 1},
                         {0, -1},
                     }) {
                    auto next_key = key;
                    for (size_t i = 0; i < key.length(); i += 2) {
                        size_t next_row = next_key[i] + d_row;
                        size_t next_col = next_key[i + 1] + d_col;
                        if (next_row >= rows || next_col >= cols) {
                            continue;
                        }
                        if (grid[next_row][next_col] != '#') {
                            next_key[i] = next_row;
                            next_key[i + 1] = next_col;
                        }
                    }
                    auto [next_it, _] = map.try_emplace(next_key, 0x7fffffff);
                    if (f + 1 < next_it->second) {
                        next_it->second = f + 1;
                        pq.emplace(f + 1, h(next_key), std::move(next_key));
                    }
                }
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
