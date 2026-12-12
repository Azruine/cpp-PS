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
#include <unordered_map>
#include <vector>

class Solver {
    std::unordered_map<char, std::vector<std::string>> map_rec;
    std::unordered_map<char, std::vector<std::string>> map_pla;
    std::unordered_map<char, std::array<int64_t, 16>> map_dist;
    enum Side : uint8_t {
        N = 0,
        E = 1,
        S = 2,
        W = 3,
    };
    void read() {
        std::string temp = "1";
        std::vector<std::string> grid;
        char key;
        while (std::getline(cin, temp)) {
            key = temp[6];
            std::getline(cin, temp);
            while (std::getline(cin, temp) && !temp.empty()) {
                grid.emplace_back(temp);
            }
            map_rec[key] = std::move(grid);
            grid.clear();
            while (std::getline(cin, temp) && !temp.empty()) {
                grid.emplace_back(temp);
            }
            map_pla[key] = std::move(grid);
            grid.clear();
            std::getline(cin, temp);
        }
    }
    std::array<int64_t, 16> rec(std::vector<std::string> const& grid) {
        auto rows = grid.size();
        auto cols = grid[0].length();
        auto mid = rows >> 1;
        auto node = [&](size_t row, size_t col, Side side) {
            return (((row * cols) + col) << 2) + as<size_t>(side);
        };
        auto total = rows * cols * 4;
        std::vector distances(total,
                              std::vector<int64_t>(total, 0x3fffffffffffffff));
        for (size_t row = 0; row < rows; row++) {
            for (size_t col = 0; col < cols; col++) {
                auto& dist = map_dist[grid[row][col]];
                for (size_t a = 0; a < 4; a++) {
                    for (size_t b = 0; b < 4; b++) {
                        distances[node(row, col, as<Side>(a))][node(
                            row, col, as<Side>(b))] = dist[(a << 2) + b];
                    }
                }
                if (col + 1 < cols) {
                    distances[node(row, col, Side::E)]
                             [node(row, col + 1, Side::W)] = 1;
                    distances[node(row, col + 1, Side::W)]
                             [node(row, col, Side::E)] = 1;
                }
                if (row + 1 < rows) {
                    distances[node(row, col, Side::S)]
                             [node(row + 1, col, Side::N)] = 1;
                    distances[node(row + 1, col, Side::N)]
                             [node(row, col, Side::S)] = 1;
                }
            }
        }
        for (size_t j = 0; j < total; j++) {
            for (size_t i = 0; i < total; i++) {
                if (distances[i][j] == 0x3fffffffffffffff) {
                    continue;
                }
                for (size_t v = 0; v < total; v++) {
                    distances[i][v] = std::min(
                        distances[i][v], distances[i][j] + distances[j][v]);
                }
            }
        }
        std::array<size_t, 4> outer{
            node(0, mid, Side::N),
            node(mid, cols - 1, Side::E),
            node(rows - 1, mid, Side::S),
            node(mid, 0, Side::W),
        };
        std::array<int64_t, 16> ret{};
        for (size_t i = 0; i < 4; i++) {
            for (size_t j = 0; j < 4; j++) {
                ret[(i << 2) + j] = distances[outer[i]][outer[j]];
            }
        }
        return ret;
    }
    void part1() {
        map_dist['.'].fill(0);
        map_dist['#'].fill(0x3fffffffffffffff);
        for (int32_t i = 0; i <= 9; i++) {
            std::unordered_map<char, std::array<int64_t, 16>> next;
            for (auto const& [key, grid] : (i == 0 ? map_pla : map_rec)) {
                next[key] = rec(grid);
            }
            map_dist = std::move(next);
        }
        cout << map_dist['T'][(Side::W * 4) + Side::E] << '\n';
    }

public:
    void solve() {
        read();
        part1();
    }
};

int main() {
    fastio();
    Solver solver;
    solver.solve();
    return 0;
}
