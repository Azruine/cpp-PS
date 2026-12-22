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
class LinearSieve {
    std::vector<int32_t> primes;
    std::vector<bool> is_prime;
    std::vector<int32_t> min_factor;
    std::vector<int8_t> mu;
    std::vector<int32_t> mertens;

public:
    explicit LinearSieve(int32_t n)
        : is_prime(n + 1, true),
          min_factor(n + 1, 0),
          mu(n + 1, 0),
          mertens(n + 1, 0) {
        is_prime[0] = is_prime[1] = false;
        mu[1] = 1;
        mertens[1] = 1;
        for (int32_t i = 2; i <= n; i++) {
            if (is_prime[i]) {
                primes.emplace_back(i);
                min_factor[i] = i;
                mu[i] = -1;
            }
            mertens[i] = mertens[i - 1] + mu[i];
            for (int32_t const& prime : primes) {
                if (prime * i > n) {
                    break;
                }
                is_prime[prime * i] = false;
                min_factor[prime * i] = prime;
                if (prime == min_factor[i]) {
                    mu[prime * i] = 0;
                    break;
                }
                mu[prime * i] -= mu[i];
            }
        }
    }
    std::vector<int32_t> const& get_primes() const { return primes; }
    std::vector<bool> const& get_is_prime() const { return is_prime; }
    std::vector<int32_t> const& get_min_factor() const { return min_factor; }
    std::vector<int8_t> const& get_mu() const { return mu; }
    std::vector<int32_t> const& get_mertens() const { return mertens; }
};
};  // namespace sieve

#include <unordered_map>

template <typename T, typename H>
class Xudhy {
    using Value = std::remove_cvref_t<std::invoke_result_t<H, int64_t>>;
    std::vector<T> const& prefix;
    std::unordered_map<int64_t, Value> memo;
    H h;

public:
    explicit Xudhy(std::vector<T> const& _prefix, H _h = {})
        : prefix(_prefix), h(std::move(_h)) {}
    Value operator()(int64_t n) {
        if (as<size_t>(n) < prefix.size()) {
            return as<Value>(prefix[n]);
        }
        if (memo.contains(n)) {
            return memo[n];
        }
        Value ret = h(n);
        for (int64_t left = 2, right = 0; left <= n; left = right + 1) {
            right = n / (n / left);
            ret -= (right - left + 1) * (*this)(n / left);
        }
        return memo[n] = ret;
    }
};

#include <algorithm>
#include <numeric>

class Solver {
    constexpr static int32_t MAX = 1'000'000;
    constexpr static int64_t MOD = 1'000'000'007;
    int64_t n = 0, k = 0, l = 0;
    sieve::LinearSieve sieve{MAX};

    bool factorize(int64_t x, std::vector<int64_t>& factors) {
        for (int64_t p : sieve.get_primes()) {
            if (p * p > x) {
                break;
            }
            if (x % p != 0) {
                continue;
            }
            x /= p;
            if (x % p == 0) {
                return false;
            }
            factors.emplace_back(p);
        }
        for (int64_t p = MAX + 1; p * p <= x; p += 2) {
            if (x % p != 0) {
                continue;
            }
            x /= p;
            if (x == p) {
                return false;
            }
            factors.emplace_back(p);
            break;
        }
        if (x > 1) {
            factors.emplace_back(x);
        }
        return true;
    }
    static int64_t pow(int64_t base, int64_t exp) {
        int64_t ret = 1;
        while (exp > 0) {
            if (exp & 1) {
                ret = ret * base % MOD;
            }
            base = base * base % MOD;
            exp >>= 1;
        }
        return ret;
    }

public:
    void solve() {
        cin >> n >> l >> k;
        std::vector<int64_t> factors;
        if (!factorize(l, factors)) {
            cout << 0;
            return;
        }
        std::vector<int32_t> list;
        list.emplace_back(1);
        for (int64_t p : factors) {
            if (n <= MAX || p > n) {
                break;
            }
            int64_t bound = n / p;
            for (size_t i = 0; i < list.size(); i++) {
                if (list[i] <= bound) {
                    list.emplace_back(list[i] * p);
                }
            }
        }
        std::ranges::sort(list);
        auto h = [&](int64_t x) -> int64_t {
            return std::ranges::upper_bound(list, x) - list.begin();
        };
        std::vector<int32_t> prefix;
        if (!factors.empty() && factors.front() <= MAX) {
            auto const& mu = sieve.get_mu();
            prefix.assign(mu.begin(), mu.end());
            // prefix.assign_range(mu);
            for (int64_t p : factors) {
                for (int64_t i = p; i <= MAX; i += p) {
                    prefix[i] = 0;
                }
            }
            std::inclusive_scan(prefix.begin(), prefix.end(), prefix.begin());
        }
        Xudhy mertens(prefix.empty() ? sieve.get_mertens() : prefix, h);
        int64_t cur = 0;
        int64_t prev = 0;
        for (int64_t left = 1, right = 0; left <= n; left = right + 1) {
            right = n / (n / left);
            cur = (cur + ((mertens(right) - prev) * pow(n / left, k))) % MOD;
            prev = mertens(right);
        }
        if (factors.size() % 2 == 1) {
            cur = -cur;
        }
        cout << (cur + MOD) % MOD << '\n';
    }
};

int main() {
    fastio();
    Solver solver;
    solver.solve();
    return 0;
}
