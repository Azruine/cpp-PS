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

#include <map>

class Solver {
    int64_t k, temp;
    std::map<int64_t, int64_t> suf_maxs;

    bool is_sorted(auto it, int64_t weight) const {
        if (it == suf_maxs.end()) {
            return true;
        }
        if (it->second != -1) {
            return it->second > weight;
        }
        it++;
        return it == suf_maxs.end() || it->first > weight;
    }

    int64_t insert(int64_t weight, int64_t lower = 0) {
        int64_t ret = 0;
        auto it = suf_maxs.lower_bound(lower);
        while (!is_sorted(it, weight)) {
            ret += add(it);
            it = suf_maxs.lower_bound(lower);
        }
        int64_t next = -1;
        if (it != suf_maxs.end() && it->first <= weight) {
            next = it->first;
            it = suf_maxs.erase(it);
        }
        suf_maxs[weight] = next;
        return ret;
    }

    int64_t add(auto it) {
        auto [right, left] = *it;
        it = suf_maxs.erase(it);
        if (left == -1) {
            auto [suf_max, next] = *it;
            left = suf_max;
            it = suf_maxs.erase(it);
            if (next != -1) {
                suf_maxs[next] = -1;
            }
        }
        int64_t sum = left + right;
        return sum + insert(sum, sum);
    }

public:
    void solve() {
        cin >> k;
        while (cin >> k) {
            suf_maxs.clear();
            int64_t res = 0;
            while (k--) {
                cin >> temp;
                res += insert(temp);
            }
            while (suf_maxs.size() > 1 || suf_maxs.begin()->second != -1) {
                res += add(suf_maxs.begin());
            }
            cout << res << '\n';
        }
    }
};

int main() {
    fastio();
    Solver solver;
    solver.solve();
    return 0;
}
