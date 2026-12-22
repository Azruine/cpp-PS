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

template <typename T, typename H = decltype([](int64_t) { return int64_t{1}; }),
          typename G = decltype([](int64_t n) { return n; })>
class Xudhy {
    using U = std::remove_cvref_t<std::invoke_result_t<H&, int64_t&>>;
    std::vector<T> const& prefix;
    std::unordered_map<int64_t, U> memo;
    H h;
    G g;

public:
    explicit Xudhy(std::vector<T> const& _prefix, H _h = {}, G _g = {})
        : prefix(_prefix), h(std::move(_h)), g(std::move(_g)) {}

    U operator()(int64_t n) {
        if (as<size_t>(n) < prefix.size()) {
            return as<U>(prefix[n]);
        }
        if (memo.contains(n)) {
            return memo[n];
        }
        U ret = h(n);
        U prv = as<U>(1);
        U cur = as<U>(1);
        for (int64_t left = 2, right = 0; left <= n; left = right + 1) {
            right = n / (n / left);
            cur = as<U>(g(right));
            ret -= (cur - prv) * (*this)(n / left);
            prv = cur;
        }
        return memo[n] = ret;
    }
};

class Solver {
    constexpr static int32_t MAX = 5'000'000;
    constexpr static int32_t MOD = 998'244'353;
    int64_t n, a, b, c, d;

    sieve::LinearSieve sieve{MAX};
    Xudhy<int32_t> mertens{sieve.get_mertens()};

    // static int64_t floor_sum(int64_t n, int64_t m, int64_t a, int64_t b) {
    //     int64_t ret = 0;
    //     while (true) {
    //         if (a >= m) {
    //             ret += n * (n - 1) / 2 * (a / m);
    //             a %= m;
    //         }
    //         if (b >= m) {
    //             ret += n * (b / m);
    //             b %= m;
    //         }
    //         int64_t y_max = (a * n) + b;
    //         if (y_max < m) {
    //             break;
    //         }
    //         n = y_max / m;
    //         b = y_max % m;
    //         std::swap(m, a);
    //     }
    //     return ret;
    // }
    static __int128_t floor_sum(int64_t n, int64_t m, int64_t a, int64_t b) {
        __int128_t ret = 0;
        while (true) {
            if (a >= m) {
                ret += as<__int128_t>(n) * (n - 1) / 2 * (a / m);
                a %= m;
            }
            if (b >= m) {
                ret += as<__int128_t>(n) * (b / m);
                b %= m;
            }
            int64_t y_max = (a * n) + b;
            if (y_max < m) {
                break;
            }
            n = y_max / m;
            b = y_max % m;
            std::swap(m, a);
        }
        return ret;
    }

public:
    void solve() {
        cin >> n;
        while (cin >> n >> a >> b >> c >> d) {
            __int128_t res = 0;
            for (int64_t left = 1, right = 0; left <= n; left = right + 1) {
                right = n / (n / left);
                res += (mertens(right) - mertens(left - 1))
                       * (floor_sum(n / left, d, c, c)
                          - floor_sum(n / left, b, a, a - 1));
            }
            cout << as<int32_t>(res % MOD) << '\n';
        }
    }
};

int main() {
    fastio();
    Solver solver;
    solver.solve();
    return 0;
}
