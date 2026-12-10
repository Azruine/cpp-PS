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

#include <queue>
#include <vector>

struct Cell {
    size_t row = 0, col = 0;
    inline static size_t rows = 0;
    inline static size_t cols = 0;
    bool is_valid() const { return row < rows && col < cols; }
    std::array<Cell, 4> adjs() {
        return {{
            {.row = row - 1, .col = col},
            {.row = row, .col = col + 1},
            {.row = row + 1, .col = col},
            {.row = row, .col = col - 1},
        }};
    }
};

class Solver {
    size_t rows = 0;
    size_t cols = 0;
    size_t trash = 0;
    std::string pat = "|-F7LJ";
    std::array<std::string, 4> conn = {
        "|LJ",
        "-FL",
        "|F7",
        "-7J",
    };
    std::array<int32_t, 128> cost = {};
    std::vector<std::string> grid;
    void read() {
        std::string temp;
        while (cin >> temp) {
            grid.emplace_back(std::move(temp));
        }
        rows = grid.size();
        cols = grid[0].size();
        Cell::rows = rows;
        Cell::cols = cols;
        cost['|'] = 2;
        cost['-'] = 3;
        cost['F'] = 5;
        cost['7'] = 7;
        cost['L'] = 11;
        cost['J'] = 13;
    }
    void part1() {
        std::queue<Cell> que;
        for (auto row : std::views::iota(0UL, rows)) {
            for (auto col : std::views::iota(0UL, cols)) {
                if (grid[row][col] == '.') {
                    que.emplace(row, col);
                }
                if (grid[row][col] == '#') {
                    trash += 1;
                }
            }
        }
        while (!que.empty()) {
            auto cur = que.front();
            que.pop();
            if (grid[cur.row][cur.col] != '.') {
                continue;
            }
            auto cand = pat;
            for (auto [i, next] : cur.adjs() | std::views::enumerate) {
                char fill = 0;
                if (next.is_valid()) {
                    fill = grid[next.row][next.col];
                } else {
                    fill = '#';
                }
                if (fill == '.') {
                    continue;
                }
                bool cont = conn[(i + 2) % 4].contains(fill);
                std::erase_if(
                    cand, [&](char c) { return conn[i].contains(c) ^ cont; });
            }
            if (cand.size() != 1) {
                continue;
            }
            grid[cur.row][cur.col] = cand[0];
            for (auto next : cur.adjs()) {
                if (next.is_valid() && grid[next.row][next.col] == '.') {
                    que.emplace(next);
                }
            }
        }
        int64_t res = 0;
        for (auto row : std::views::iota(0UL, rows)) {
            for (auto col : std::views::iota(0UL, cols)) {
                res += cost[grid[row][col]] * (1000 * col + row + 1);
            }
        }
        cout << res << '\n';
    }
    std::string cands(Cell cur) {
        auto cand = pat;
        for (auto [i, next] : cur.adjs() | std::views::enumerate) {
            char fill = next.is_valid() ? grid[next.row][next.col] : '#';
            if (fill == '.') {
                continue;
            }
            bool cont = conn[(i + 2) % 4].contains(fill);
            std::erase_if(cand,
                          [&](char c) { return conn[i].contains(c) ^ cont; });
        }
        return cand;
    }
    bool propa() {
        std::queue<Cell> que;
        for (auto row : std::views::iota(0UL, rows)) {
            for (auto col : std::views::iota(0UL, cols)) {
                if (grid[row][col] == '.') {
                    que.emplace(row, col);
                }
            }
        }
        while (!que.empty()) {
            auto cur = que.front();
            que.pop();
            if (grid[cur.row][cur.col] != '.') {
                continue;
            }
            auto cand = cands(cur);
            if (cand.empty()) {
                return false;
            }
            if (cand.size() != 1) {
                continue;
            }
            grid[cur.row][cur.col] = cand[0];
            for (auto next : cur.adjs()) {
                if (next.is_valid() && grid[next.row][next.col] == '.') {
                    que.emplace(next);
                }
            }
        }
        return true;
    }
    bool mini() {
        std::vector<std::vector<bool>> vistied(rows, std::vector<bool>(cols));
        for (auto row : std::views::iota(0UL, rows)) {
            for (auto col : std::views::iota(0UL, cols)) {
                if (grid[row][col] == '.' || grid[row][col] == '#'
                    || vistied[row][col]) {
                    continue;
                }
                Cell start{.row = row, .col = col};
                Cell cur = start;
                size_t back = 4;
                size_t len = 0;
                while (true) {
                    vistied[cur.row][cur.col] = true;
                    len += 1;
                    char cell = grid[cur.row][cur.col];
                    size_t dist = 0;
                    while (dist < 4
                           && (dist == back || !conn[dist].contains(cell))) {
                        dist += 1;
                    }
                    if (dist == 4) {
                        return true;
                    }
                    auto next = cur.adjs()[dist];
                    if (grid[next.row][next.col] == '.') {
                        break;
                    }
                    if (next.row == start.row && next.col == start.col) {
                        if (len < (rows * cols) - trash) {
                            return true;
                        }
                        break;
                    }
                    back = (dist + 2) % 4;
                    cur = next;
                }
            }
        }
        return false;
    }
    bool bt() {
        if (!propa() || mini()) {
            return false;
        }
        Cell real;
        std::string reals;
        bool found = false;
        for (auto row : std::views::iota(0UL, rows)) {
            for (auto col : std::views::iota(0UL, cols)) {
                if (grid[row][col] != '.') {
                    continue;
                }
                auto cand = cands({.row = row, .col = col});
                if (!found || cand.size() < reals.size()) {
                    real = {.row = row, .col = col};
                    reals = std::move(cand);
                    found = true;
                }
            }
        }
        if (!found) {
            return true;
        }
        for (char ch : reals) {
            auto saved = grid;
            grid[real.row][real.col] = ch;
            if (bt()) {
                return true;
            }
            grid = std::move(saved);
        }
        return false;
    }
    void part2() {
        bt();
        int64_t res = 0;
        for (auto row : std::views::iota(0UL, rows)) {
            for (auto col : std::views::iota(0UL, cols)) {
                res += cost[grid[row][col]] * (1000 * col + row + 1);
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
