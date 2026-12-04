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
#include <numeric>
#include <ranges>
#include <vector>

namespace geo {
struct Point {
    int64_t x = 0;
    int64_t y = 0;
    auto operator<=>(Point const&) const = default;
    Point& operator+=(Point const& other) {
        x += other.x;
        y += other.y;
        return *this;
    }
    Point& operator-=(Point const& other) {
        x -= other.x;
        y -= other.y;
        return *this;
    }
    Point operator+(Point const& other) const {
        Point ret = *this;
        ret += other;
        return ret;
    }
    Point operator-(Point const& other) const {
        Point ret = *this;
        ret -= other;
        return ret;
    }
    int64_t dot(Point const& other) const {
        return (x * other.x) + (y * other.y);
    }
    int64_t square() const { return (x * x) + (y * y); }
    friend int64_t dot(Point const& lhs, Point const& rhs) {
        return (lhs.x * rhs.x) + (lhs.y * rhs.y);
    }
    friend std::istream& operator>>(std::istream& is, Point& ptr) {
        return is >> ptr.x >> ptr.y;
    }
};
static int64_t cross(Point const& a, Point const& b) {
    return (a.x * b.y) - (a.y * b.x);
}
static int64_t area(Point const& a, Point const& b, Point const& c) {
    return cross(b - a, c - a);
}
static auto ccw(Point const& a, Point const& b, Point const& c) {
    return area(a, b, c) <=> 0;
}

std::vector<Point> convex(std::vector<Point> const& ptrs) {
    std::vector<Point> stk;
    for (auto const& ptr : ptrs) {
        while (stk.size() > 1
               && ccw(stk[stk.size() - 2], stk[stk.size() - 1], ptr) <= 0) {
            stk.pop_back();
        }
        stk.emplace_back(ptr);
    }
    size_t lower = stk.size();
    for (auto const& ptr : ptrs | std::views::reverse | std::views::drop(1)) {
        while (stk.size() > lower
               && ccw(stk[stk.size() - 2], stk[stk.size() - 1], ptr) <= 0) {
            stk.pop_back();
        }
        stk.emplace_back(ptr);
    }
    stk.pop_back();
    return stk;
}
// static int64_t dist(Point const& a, Point const& b) {
//     Point diff = a - b;
//     return diff.dot(diff);
// }
// static std::vector<size_t> convex(std::vector<Point> const& ptrs,
//                                   std::vector<size_t> const& ids) {
//     size_t n = ids.size();
//     if (n < 3) {
//         return ids;
//     }
//     std::vector<size_t> ret;
//     for (auto const& id : ids) {
//         while (ret.size() > 1
//                && (ccw(ptrs[ret[ret.size() - 2]], ptrs[ret[ret.size() - 1]],
//                        ptrs[id])
//                    <= 0)) {
//             ret.pop_back();
//         }
//         ret.emplace_back(id);
//     }
//     size_t prev_size = ret.size();
//     for (auto const& id : ids | std::views::reverse | std::views::drop(1)) {
//         while (ret.size() > prev_size
//                && (ccw(ptrs[ret[ret.size() - 2]], ptrs[ret[ret.size() - 1]],
//                        ptrs[id])
//                    <= 0)) {
//             ret.pop_back();
//         }
//         ret.emplace_back(id);
//     }
//     ret.pop_back();
//     return ret;
// }
// Decremental convex hull in O(n log n)
// From "Applications of a semi-dynamic convex hull algorithm" by J. Hershberger
// and S. Suri
// https://github.com/dacin21/dacin21_codebook/blob/master/geometry/onion_decomposition.cpp
// 양파로 출제자 한 대 치고 싶은데
/*
sort ptrs
make tree - leaf = Point
build - build a chain
find bridge - common tangent of two chains
fix chain - connect two chains

make tree o

fix chain o

find bridge o

split Wlw
비재귀로 하는거 좋은 생각이 아니었던거 같은데

erase as logn

맨 처음에 upper + lower가 1, 2 사분면 점들 가지고 만든 껍질
next가 비었거나 y가 감소하면 전체 껍질로 넘어감

전체 껍질은 루프 돌 수 있음

y가 감소해야 하니까 전체 껍질 가기 전에 루프는 안됨
*/

using opt_t = std::optional<size_t>;

struct ListNode {
    opt_t prev, next;
};

struct TreeNode {
    opt_t head, tail;
    opt_t lleft, rright;
};

class HullTree {
    std::vector<Point> const& ptrs;

    size_t size = 0;
    std::vector<ListNode> links;
    std::vector<TreeNode> tree;
    std::vector<opt_t> leaf;

public:
    explicit HullTree(std::vector<geo::Point> const& _ptrs) : ptrs(_ptrs) {}

    void init(size_t n) {
        size = std::bit_ceil(n);
        links.clear();
        leaf.clear();
        tree.clear();
        links.resize(ptrs.size());
        leaf.resize(ptrs.size());
        tree.resize(size << 1);
    }

    void set_leaf(std::vector<size_t> const& idxs) {
        for (auto [i, idx] : idxs | std::views::enumerate) {
            leaf[idx] = size + i;
            tree[leaf[idx].value()].head = idx;
            tree[leaf[idx].value()].tail = idx;
            tree[leaf[idx].value()].lleft.reset();
        }
    }

    void build() {
        for (size_t i = size - 1; i > 0; i--) {
            pull(i);
        }
    }

    void pull(size_t i, size_t cnt = 0) {
        auto& parent = tree[i];
        auto& left = tree[i << 1];
        auto& right = tree[(i << 1) + 1];
        if (!(left.head.has_value() && right.head.has_value())) {
            auto& child = left.head.has_value() ? left : right;
            parent.head = child.head;
            parent.tail = child.tail;
            parent.lleft.reset();
            parent.rright.reset();
            child.head.reset();
            child.tail.reset();
            return;
        }
        size_t l = left.head.value();
        size_t r = right.head.value();

        if (cnt != 0) {
            l = parent.lleft.value_or(left.tail.value());
            r = parent.rright.value_or(right.head.value());
        }
        join(i, find_bridge(l, r, cnt == i << 1));
    }

    // void pull(size_t i) {
    //     auto& parent = tree[i];
    //     auto& left = tree[i << 1];
    //     auto& right = tree[(i << 1) + 1];
    //     if (!(left.head.has_value() && right.head.has_value())) {
    //         auto& child = left.head.has_value() ? left : right;
    //         parent.head = child.head;
    //         parent.tail = child.tail;
    //         parent.lleft.reset();
    //         parent.rright.reset();
    //         child.head.reset();
    //         child.tail.reset();
    //         return;
    //     }
    //     auto [lleft, rright] =
    //         find_bridge(left.head.value(), right.head.value());
    //     join(i, lleft, rright);
    // }

    std::pair<size_t, size_t> find_bridge(size_t left, size_t right,
                                          bool rev = false) const {
        auto next_t = rev ? &ListNode::prev : &ListNode::next;
        auto& first = rev ? left : right;
        auto& second = rev ? right : left;
        while (true) {
            auto next = links[first].*next_t;
            if (next.has_value()
                && ccw(ptrs[left], ptrs[right], ptrs[next.value()]) <= 0) {
                first = next.value();
                continue;
            }
            next = links[second].*next_t;
            if (next.has_value()
                && ccw(ptrs[left], ptrs[right], ptrs[next.value()]) < 0) {
                second = next.value();
                continue;
            }
            break;
        }
        return {left, right};
    }

    void join(size_t i, std::pair<size_t, size_t> bridge) {
        auto& parent = tree[i];
        auto& left = tree[i << 1];
        auto& right = tree[(i << 1) + 1];
        parent.head = left.head;
        parent.tail = right.tail;
        parent.lleft = bridge.first;
        parent.rright = bridge.second;

        left.head = links[bridge.first].next;
        if (left.head.has_value()) {
            links[left.head.value()].prev.reset();
        } else {
            left.tail.reset();
        }

        right.tail = links[bridge.second].prev;
        if (right.tail.has_value()) {
            links[right.tail.value()].next.reset();
        } else {
            right.head.reset();
        }

        links[bridge.first].next = bridge.second;
        links[bridge.second].prev = bridge.first;
    }

    void join(size_t i, size_t lleft, size_t rright) {
        auto& parent = tree[i];
        auto& left = tree[i << 1];
        auto& right = tree[(i << 1) + 1];
        parent.head = left.head;
        parent.tail = right.tail;
        parent.lleft = lleft;
        parent.rright = rright;

        left.head = links[lleft].next;
        if (left.head.has_value()) {
            links[left.head.value()].prev.reset();
        } else {
            left.tail.reset();
        }

        right.tail = links[rright].prev;
        if (right.tail.has_value()) {
            links[right.tail.value()].next.reset();
        } else {
            right.head.reset();
        }

        links[lleft].next = rright;
        links[rright].prev = lleft;
    }

    void split(size_t i, size_t cchild) {
        auto& parent = tree[i];
        if (!parent.lleft.has_value()) {
            auto& child = tree[cchild];
            child.head = parent.head;
            child.tail = parent.tail;
            parent = {};
            return;
        }
        auto& left = tree[i << 1];
        auto& right = tree[(i << 1) + 1];
        size_t lleft = parent.lleft.value();
        size_t rright = links[lleft].next.value();
        links[lleft].next = left.head;
        if (left.head.has_value()) {
            links[left.head.value()].prev = lleft;
        } else {
            left.tail = lleft;
        }
        left.head = parent.head;
        links[rright].prev = right.tail;
        if (right.tail.has_value()) {
            links[right.tail.value()].next = rright;
        } else {
            right.head = rright;
        }
        right.tail = parent.tail;
        parent.head.reset();
        parent.tail.reset();
    }

    void erase(size_t i) {
        if (!leaf[i].has_value()) {
            return;
        }
        size_t pos = leaf[i].value();
        for (size_t j = std::bit_width(pos) - 1; j > 0; j--) {
            size_t child = pos >> (j - 1);
            size_t cur = child >> 1;
            split(cur, child);
            if (tree[cur].lleft.has_value() && tree[cur].lleft.value() == i) {
                tree[cur].lleft = links[i].next;
            }
            if (tree[cur].rright.has_value() && tree[cur].rright.value() == i) {
                tree[cur].rright = links[i].prev;
            }
        }
        tree[pos] = {};
        links[i] = {};
        leaf[i].reset();
        for (size_t child = pos; child > 1; child >>= 1) {
            pull(child >> 1, child);
        }
    }

    bool contains(size_t i) const {
        auto cur = tree[1].head;
        while (cur.has_value()) {
            if (cur.value() == i) {
                return true;
            }
            cur = links[cur.value()].next;
        }
        return false;
    }

    friend std::pair<opt_t, bool> next_ccw(HullTree const& cur,
                                           HullTree const& other, size_t i) {
        auto next = cur.links[i].next;
        if (next.has_value()) {
            return {next, false};
        }
        next = other.links[i].next;
        return {next, next.has_value()};
    }
};
};  // namespace geo

#include <cmath>

class Solver {
    int64_t len = 0;
    size_t n = 0;
    std::vector<geo::Point> ptrs;
    std::vector<size_t> ptr_idx;

public:
    void solve() {
        cin >> n;
        ptrs.resize(n);
        for (auto& ptr : ptrs) {
            cin >> ptr;
        }
        std::ranges::sort(ptrs);
        auto res = geo::convex(ptrs);
        cout << res.size();
    }
    // void solve() {
    //     cin >> n >> len;
    //     ptrs.resize(n + 1);
    //     ptr_idx.resize(n + 1);
    //     std::ranges::iota(ptr_idx, 0);
    //     for (auto& ptr : ptrs | std::views::drop(1)) {
    //         cin >> ptr;
    //     }
    //     std::ranges::sort(ptr_idx, std::less<>(),
    //                       [&](auto x) { return ptrs[x]; });
    //     std::vector<size_t> lower_ptrs;
    //     for (auto i : ptr_idx) {
    //         if (ptrs[i].square() > len * len) {
    //             continue;
    //         }
    //         if (i == 0 || ptrs[i].y > 0) {
    //             lower_ptrs.emplace_back(i);
    //         }
    //     }
    //     std::vector<size_t> upper_ptrs(lower_ptrs.rbegin(),
    //     lower_ptrs.rend()); geo::HullTree upper(ptrs); geo::HullTree
    //     lower(ptrs); upper.init(upper_ptrs.size());
    //     upper.set_leaf(upper_ptrs);
    //     upper.build();
    //     lower.init(lower_ptrs.size());
    //     lower.set_leaf(lower_ptrs);
    //     lower.build();
    //     size_t cur = 0;
    //     bool is_upper = false;
    //     long double rem = len;
    //     // std::cerr << "first loop\n";
    //     while (true) {
    //         auto [next, flip] = is_upper ? next_ccw(upper, lower, cur)
    //                                      : next_ccw(lower, upper, cur);
    //         // go to full hull
    //         if (!next.has_value() || ptrs[next.value()].y <= ptrs[cur].y) {
    //             break;
    //         }
    //         auto del = ptrs[next.value()] - ptrs[cur];
    //         long double dist = del.square();
    //         // remove far ptr
    //         if (dist > rem * rem) {
    //             // std::cerr << next.value() << '\n';
    //             upper.erase(next.value());
    //             lower.erase(next.value());
    //             continue;
    //         }
    //         rem -= std::sqrt(dist);
    //         if (cur == 0) {
    //             // std::cerr << "0 removed\n";
    //             upper.erase(0);
    //             lower.erase(0);
    //         }
    //         cur = next.value();
    //         is_upper ^= flip;
    //     }
    //     lower_ptrs.clear();
    //     for (auto i : ptr_idx) {
    //         if ((ptrs[i] - ptrs[cur]).square() > rem * rem) {
    //             continue;
    //         }
    //         if (i != 0 || cur == 0) {
    //             lower_ptrs.emplace_back(i);
    //         }
    //     }
    //     upper_ptrs.assign(lower_ptrs.rbegin(), lower_ptrs.rend());
    //     upper.init(upper_ptrs.size());
    //     upper.set_leaf(upper_ptrs);
    //     upper.build();
    //     lower.init(lower_ptrs.size());
    //     lower.set_leaf(lower_ptrs);
    //     lower.build();
    //     is_upper = upper.contains(cur);
    //     size_t start = cur;
    //     long double loop = 0;
    //     // std::cerr << "second loop\n";
    //     while (true) {
    //         auto [next, flip] = is_upper ? next_ccw(upper, lower, cur)
    //                                      : next_ccw(lower, upper, cur);
    //         // exit
    //         if (!next.has_value()) {
    //             if (cur == 0) {
    //                 cout << -1;
    //             } else {
    //                 cout << cur;
    //             }
    //             return;
    //         }
    //         auto del = ptrs[next.value()] - ptrs[cur];
    //         long double dist = del.square();
    //         // remove far ptr
    //         if (dist > rem * rem) {
    //             // std::cerr << next.value() << '\n';
    //             upper.erase(next.value());
    //             lower.erase(next.value());
    //             start = cur;
    //             loop = 0;
    //             continue;
    //         }
    //         rem -= std::sqrt(dist);
    //         loop += std::sqrt(dist);
    //         if (cur == 0) {
    //             // std::cerr << "0 removed\n";
    //             upper.erase(0);
    //             lower.erase(0);
    //             start = next.value();
    //             loop = 0;
    //         } else if (next.value() == start) {
    //             rem = std::fmod(rem, loop);  // looooooop
    //             loop = 0;
    //         }
    //         cur = next.value();
    //         is_upper ^= flip;
    //     }
    // }
};

int main() {
    fastio();
    Solver solver;
    solver.solve();
    return 0;
}
