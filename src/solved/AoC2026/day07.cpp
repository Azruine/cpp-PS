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
#include <map>
#include <numeric>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
#include <variant>
#include <vector>

struct Point {
    int32_t x = 0, y = 0;
    friend std::istream& operator>>(std::istream& is, Point& ptr) {
        return is >> ptr.x >> ptr.y;
    }
};

struct Offset {
    std::string base;
    Point delta;
};

struct Mid {
    std::string ptr1, ptr2;
};

struct Rat {
    int64_t n = 0, d = 1;
    Rat() = default;
    Rat(int64_t a) : n(a) {}
    Rat(int64_t a, int64_t b) { *this = reduced(a, b); }
    bool operator==(Rat const& other) const = default;
    Rat operator-() const { return reduced(-as<__int128_t>(n), d); }
    Rat operator+(Rat const& other) const {
        return reduced(
            as<__int128_t>(n) * other.d + as<__int128_t>(d) * other.n,
            as<__int128_t>(d) * other.d);
    }
    Rat operator-(Rat const& other) const {
        return reduced(
            as<__int128_t>(n) * other.d - as<__int128_t>(d) * other.n,
            as<__int128_t>(d) * other.d);
    }
    Rat operator*(Rat const& other) const {
        return reduced(as<__int128_t>(n) * other.n,
                       as<__int128_t>(d) * other.d);
    }
    Rat operator/(Rat const& other) const {
        return reduced(as<__int128_t>(n) * other.d,
                       as<__int128_t>(d) * other.n);
    }
    Rat& operator+=(Rat const& other) { return *this = *this + other; }
    Rat& operator-=(Rat const& other) { return *this = *this - other; }
    static Rat reduced(__int128_t a, __int128_t b) {
        if (b < 0) {
            a = -a;
            b = -b;
        }
        __int128_t g = a < 0 ? -a : a;
        __int128_t r = b;
        while (r != 0) {
            __int128_t nx = g % r;
            g = r;
            r = nx;
        }
        a /= g;
        b /= g;
        Rat ret{};
        ret.n = as<int64_t>(a);
        ret.d = as<int64_t>(b);
        return ret;
    }
    friend std::ostream& operator<<(std::ostream& os, Rat const& r) {
        os << r.n;
        if (r.d != 1) {
            os << '/' << r.d;
        }
        return os;
    }
};

using Rule = std::variant<Point, Offset, Mid>;

/*
A is at 10606,13707
B is +17,-161 from A
C is -91,+60 from D
E is at 10379,13888
G is +0,-0 from H
SHOVEL is between F and C
F is at 9960,13817
D is between E and B
*/

class Solver {
    std::unordered_map<std::string, Rule> map;
    std::vector<std::pair<std::string, Rule>> rules;
    void read() {
        std::string str;
        while (std::getline(cin, str)) {
            std::ranges::replace(str, ',', ' ');
            std::istringstream in(str);
            std::string name, skip, token;
            in >> name >> skip >> token;
            if (token == "at") {
                Point ptr;
                in >> ptr;
                map[name] = ptr;
            } else if (token == "between") {
                Mid mid;
                in >> mid.ptr1 >> skip >> mid.ptr2;
                map[name] = mid;
            } else {
                Offset off;
                off.delta.x = stoi(token);
                in >> off.delta.y >> skip >> off.base;
                map[name] = off;
            }
            rules.emplace_back(name, map[name]);
        }
    }
    void part1() {
        std::vector<std::string> stk;
        std::unordered_set<std::string> active;
        std::unordered_map<std::string, Point> memo;
        active.insert("SHOVEL");
        stk.emplace_back("SHOVEL");
        auto insert = [&](std::string& name) {
            if (memo.contains(name)) {
                return true;
            }
            if (active.contains(name)) {
                std::cerr << name;
                exit(-1);
            }
            active.insert(name);
            stk.emplace_back(name);
            return false;
        };

        while (!stk.empty()) {
            auto cur_var = map[stk.back()];
            Point ptr;
            if (auto* cur = std::get_if<Point>(&cur_var)) {
                ptr = *cur;
            }
            if (auto* cur = std::get_if<Offset>(&cur_var)) {
                if (!insert(cur->base)) {
                    continue;
                }
                ptr.x = memo[cur->base].x + cur->delta.x;
                ptr.y = memo[cur->base].y + cur->delta.y;
            }
            if (auto* cur = std::get_if<Mid>(&cur_var)) {
                if (!insert(cur->ptr1) || !insert(cur->ptr2)) {
                    continue;
                }
                ptr.x = std::midpoint(memo[cur->ptr1].x, memo[cur->ptr2].x);
                ptr.y = std::midpoint(memo[cur->ptr1].y, memo[cur->ptr2].y);
            }
            memo[stk.back()] = ptr;
            active.erase(stk.back());
            stk.pop_back();
        }
        cout << memo["SHOVEL"].x << ',' << memo["SHOVEL"].y << '\n';
    }
    void part2() {
        struct Row {
            std::map<std::string, Rat> map;
            Rat tar, x, y;
            void add(std::string const& name, Rat const& coef) {
                if (name == "X") {
                    tar += coef;
                    return;
                }
                auto& val = map[name];
                val += coef;
                if (val.n == 0) {
                    map.erase(name);
                }
            }
        };
        std::unordered_map<std::string, Row> basis;

        for (auto [name, rule] : rules) {
            Row row;
            if (auto* ptr = std::get_if<Point>(&rule)) {
                row.add(name, 1);
                row.x = ptr->x;
                row.y = ptr->y;
            } else if (auto* off = std::get_if<Offset>(&rule)) {
                row.add(name, 1);
                row.add(off->base, -1);
                row.x = off->delta.x;
                row.y = off->delta.y;
            } else if (auto* mid = std::get_if<Mid>(&rule)) {
                row.add(name, 2);
                row.add(mid->ptr1, -1);
                row.add(mid->ptr2, -1);
            }
            while (!row.map.empty()) {
                auto [pv, coef] = *row.map.begin();
                auto [it, ins] = basis.try_emplace(pv, row);
                if (ins) {
                    break;
                }
                Row& base = it->second;
                Rat scale = coef / base.map[pv];
                for (auto& [v, c] : base.map) {
                    row.add(v, -scale * c);
                }
                row.tar -= scale * base.tar;
                row.x -= scale * base.x;
                row.y -= scale * base.y;
            }
            if (row.map.empty() && row.tar.n != 0) {
                cout << row.x / row.tar << ',' << row.y / row.tar;
                return;
            }
        }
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
