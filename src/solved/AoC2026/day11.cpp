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

#include <sstream>
#include <vector>

struct Interval {
    int64_t left, right;
};

class Function {
    enum class Condition : uint8_t {
        None = 0,
        Lt = 1,
        Gt = 2,
    };
    bool sign = true;  // true for +, false for -
    int64_t value = 0;
    Condition cnd = Condition::None;
    int64_t threshold = 0;

    bool active(int64_t acc) const {
        switch (cnd) {
            case Condition::Lt:
                return acc < threshold;
            case Condition::Gt:
                return acc > threshold;
            default:
                return true;
        }
    }

public:
    static Function parse(std::string const& line) {
        std::istringstream is(line);
        std::string lhs, eq, a, op, b, kw, acc2, cmp;
        Function ret;
        is >> lhs >> eq >> a >> op >> b;
        if (a == "acc") {
            ret.sign = true;
            ret.value = std::stoll(b);
        } else {
            ret.sign = false;
            ret.value = std::stoll(a);
        }
        if (is >> kw >> acc2 >> cmp >> ret.threshold) {
            ret.cnd = (cmp == "<") ? Condition::Lt : Condition::Gt;
        }
        return ret;
    }
    int64_t run(int64_t acc) const {
        return active(acc) ? (sign ? acc : -acc) + value : acc;
    }
    void rev_run(Interval interval, std::vector<Interval>& intervals) const {
        Interval res;
        if (cnd == Condition::Lt) {
            res.left = std::max(interval.left, threshold);
            res.right = interval.right;
            if (res.left <= res.right) {
                intervals.emplace_back(res);
            }
        } else if (cnd == Condition::Gt) {
            res.left = interval.left;
            res.right = std::min(interval.right, threshold);
            if (res.left <= res.right) {
                intervals.emplace_back(res);
            }
        }
        if (sign) {
            res.left = interval.left - value;
            res.right = interval.right - value;
        } else {
            res.left = value - interval.right;
            res.right = value - interval.left;
        }
        if (cnd == Condition::Lt) {
            res.right = std::min(res.right, threshold - 1);
        } else if (cnd == Condition::Gt) {
            res.left = std::max(res.left, threshold + 1);
        }
        if (res.left <= res.right) {
            intervals.emplace_back(res);
        }
    }
};

#include <algorithm>

class Solver {
    std::vector<Function> funcs;
    void read() {
        std::string temp;
        while (std::getline(cin, temp)) {
            if (temp.empty()) {
                continue;
            }
            funcs.emplace_back(Function::parse(temp));
        }
    }
    void part1() {
        int64_t acc = 2026;
        for (auto& func : funcs) {
            acc = func.run(acc);
        }
        cout << acc << '\n';
    }
    void merge(std::vector<Interval>& intervals) {
        std::ranges::sort(intervals, {}, &Interval::left);
        std::vector<Interval> res;
        for (auto const& interval : intervals) {
            if (!res.empty() && interval.left <= res.back().right + 1) {
                res.back().right = std::max(res.back().right, interval.right);
            } else {
                res.emplace_back(interval);
            }
        }
        intervals = std::move(res);
    }
    void part2() {
        std::vector<Interval> cur{{.left = 2026, .right = 2026}};
        std::vector<Interval> next;
        for (auto& func : std::views::reverse(funcs)) {
            next.clear();
            for (auto const& interval : cur) {
                func.rev_run(interval, next);
            }
            merge(next);
            std::swap(cur, next);
        }
        int64_t res = 0;
        for (auto const& iv : cur) {
            res += iv.right - iv.left + 1;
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
