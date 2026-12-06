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

#include <vector>

namespace sieve {
template <typename T>
    requires std::is_integral_v<T>
class LinearSieve {
public:
    explicit LinearSieve(T n) : is_prime(n + 1, true), min_factor(n + 1, 0) {
        is_prime[0] = is_prime[1] = false;
        for (T i = 2; i <= n; i++) {
            if (is_prime[i]) {
                primes.push_back(i);
                min_factor[i] = i;
            }
            for (T const& prime : primes) {
                if (prime * i > n || prime > min_factor[i]) {
                    break;
                }
                is_prime[prime * i] = false;
                min_factor[prime * i] = prime;
            }
        }
    }
    std::vector<T> const& get_primes() const { return primes; }
    std::vector<bool> const& get_is_prime() const { return is_prime; }
    std::vector<T> const& get_min_factor() const { return min_factor; }

private:
    std::vector<T> primes;
    std::vector<bool> is_prime;
    std::vector<T> min_factor;
};
};  // namespace sieve

#include <algorithm>
#include <bitset>
#include <ranges>
#include <unordered_set>

class Solver {
    constexpr static size_t MAX = 25;
    size_t n = 0;
    std::vector<int32_t> arr;
    sieve::LinearSieve<int32_t> sieve{2'010};
    std::unordered_set<std::bitset<MAX>> set;

public:
    void solve() {
        cin >> n;
        arr.resize(n);
        std::vector<int32_t> res;
        std::vector<int32_t> odds;
        std::vector<int32_t> evens;
        for (auto& elem : arr) {
            cin >> elem;
            if ((elem ^ arr[0]) & 1) {
                odds.emplace_back(elem);
            } else {
                evens.emplace_back(elem);
            }
        }
        if (odds.size() != evens.size()) {
            cout << -1;
            return;
        }
        std::array<std::bitset<MAX>, MAX> adj{};
        for (auto i : std::views::iota(0UL, n >> 1)) {
            for (auto j : std::views::iota(0UL, n >> 1)) {
                if (sieve.get_is_prime()[odds[i] + evens[j]]) {
                    adj[j].set(i);
                }
            }
        }
        std::vector<bool> visited(1UL << (n >> 1));
        std::vector<std::bitset<MAX>> stk;
        std::bitset<MAX> cand = adj[0];
        stk.emplace_back((1UL << (n >> 1)) - 1);
        while (!stk.empty()) {
            auto cur = stk.back();
            stk.pop_back();
            if ((cur & cand).none()) {
                continue;
            }
            auto left = cur.count();
            if (left == 1) {
                res.emplace_back(odds[cur._Find_first()]);
                cand.reset(cur._Find_first());
                continue;
            }
            auto next_set = adj[left - 1] & cur;
            for (auto i = next_set._Find_first(); i < MAX;
                 i = next_set._Find_next(i)) {
                auto next = cur;
                next.reset(i);
                if (visited[next.to_ullong()]) {
                    continue;
                }
                visited[next.to_ullong()] = true;
                stk.emplace_back(next);
            }
        }
        std::ranges::sort(res);
        if (res.empty()) {
            cout << -1;
            return;
        }
        for (auto& elem : res) {
            cout << elem << ' ';
        }
    }
};

int main() {
    fastio();
    Solver solver;
    solver.solve();
    return 0;
}
