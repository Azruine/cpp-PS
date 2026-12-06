/*==== Copyright 2025 Azruine ====*/

#include <iostream>
#include <ranges>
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
#include <cmath>
#include <queue>
#include <sstream>
#include <vector>

class Solver {
    size_t n = 0;
    std::vector<std::vector<size_t>> adjs;
    void read() {
        std::string str;
        while (cin >> str) {
            size_t u = 0;
            size_t v = 0;
            char delim = 0;
            std::istringstream istr(str);
            istr >> u;
            u -= 1;
            while (n <= u) {
                adjs.emplace_back();
                n += 1;
            }
            while (istr >> delim >> v) {
                v -= 1;
                while (n <= v) {
                    adjs.emplace_back();
                    n += 1;
                }
                adjs[u].emplace_back(v);
                adjs[v].emplace_back(u);
            }
        }
        for (auto& arr : adjs) {
            std::ranges::sort(arr);
            arr.erase(std::ranges::unique(arr).begin(), arr.end());
        }
    }
    void part1() {
        std::queue<size_t> que;
        std::vector<size_t> dist(n, n + 1);
        for (auto [i, adj] : adjs | std::views::enumerate) {
            if (adj.size() < 4) {
                dist[i] = 0;
                que.emplace(i);
            }
        }
        while (!que.empty()) {
            auto cur = que.front();
            que.pop();
            for (auto next : adjs[cur]) {
                if (dist[next] < n + 1) {
                    continue;
                }
                dist[next] = dist[cur] + 1;
                que.emplace(next);
            }
        }
        auto max = std::ranges::max_element(dist);
        cout << std::distance(dist.begin(), max) + 1 << '\n';
    }
    void part2() {
        size_t cnt = std::ranges::count(
            adjs | std::views::transform([](auto& rng) { return rng.size(); }),
            0UL);
        cnt = n - cnt;
        auto rows = as<size_t>(std::sqrt(cnt));
        while (rows * rows < cnt) {
            rows += 1;
        }
        while (rows * rows > cnt) {
            rows -= 1;
        }
        auto cols = rows;
        std::vector<std::vector<size_t>> grid(rows, std::vector(cols, n));
        /*
        The light with ID 1 goes at coordinates 47,30.
        The light with ID 2 goes at coordinates 29,59.
        The light with ID 3 goes at coordinates 56,35.
        */
        // check corner
        std::vector<size_t> corners;
        std::vector<size_t> borders;
        for (auto [i, adj] : adjs | std::views::enumerate) {
            if (adj.size() == 2) {
                corners.emplace_back(i);
            }
            if (adj.size() == 3) {
                borders.emplace_back(i);
            }
        }
        grid[0][0] = corners[0];
        std::vector<bool> used(adjs.size(), false);
        used[corners[0]] = true;
        for (size_t cur = 1; cur < cnt; cur++) {
            size_t row = cur / cols;
            size_t col = cur % cols;
            size_t prev = 0;
            if (row == 0) {
                prev = grid[row][col - 1];
            } else {
                prev = grid[row - 1][col];
            }
            for (auto next : adjs[prev]) {
                if (used[next] || (row == 0 && adjs[next].size() == 4)) {
                    continue;
                }
                grid[row][col] = next;
                used[next] = true;
                break;
            }
        }
        std::vector<std::pair<int32_t, int32_t>> lights(n);
        for (auto row : std::views::iota(0UL, rows)) {
            for (auto col : std::views::iota(0UL, cols)) {
                lights[grid[row][col]] = {row, col};
            }
        }
        auto [row0, col0] = lights[0];
        auto& [row1, col1] = lights[1];
        if ((row1 > row0 ? row1 - row0 : row0 - row1) != 18) {
            for (auto& [row, col] : lights) {
                std::swap(row, col);
            }
        }
        std::tie(row0, col0) = lights[0];
        bool row_flip = row1 < row0;
        bool col_flip = col1 > col0;
        for (auto& [row, col] : lights) {
            row = 47 + (row_flip ? row - row0 : row0 - row);
            col = 30 + (col_flip ? col - col0 : col0 - col);
        }
        cout << lights[2025].first << ',' << lights[2025].second;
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
