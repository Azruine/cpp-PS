/*==== Copyright 2025 Azruine ====*/

#include <iostream>
#include <ratio>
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
    std::vector<T> primes;
    std::vector<bool> is_prime;
    std::vector<T> min_factor;
    std::vector<int8_t> mu;
    std::vector<T> phi;
    std::vector<T> phi_sum;
    T MOD = 0;

public:
    explicit LinearSieve(T n, T m)
        : is_prime(n + 1, true),
          min_factor(n + 1, 0),
          mu(n + 1, 0),
          phi(n + 1, 0),
          phi_sum(n + 1, 0),
          MOD(m) {
        is_prime[0] = is_prime[1] = false;
        mu[1] = 1;
        phi[1] = 1;
        phi_sum[1] = 1 % MOD;
        for (T i = 2; i <= n; i++) {
            if (is_prime[i]) {
                primes.push_back(i);
                min_factor[i] = i;
                mu[i] = -1;
                phi[i] = i - 1;
            }
            phi_sum[i] = (phi_sum[i - 1] + phi[i]) % MOD;
            for (T const& prime : primes) {
                if (prime * i > n || prime > min_factor[i]) {
                    break;
                }
                is_prime[prime * i] = false;
                min_factor[prime * i] = prime;
                mu[prime * i] = prime == min_factor[i] ? 0 : -mu[i];
                phi[prime * i] = prime == min_factor[i] ? phi[i] * prime
                                                        : phi[i] * (prime - 1);
            }
        }
    }
    std::vector<T> const& get_primes() const { return primes; }
    std::vector<bool> const& get_is_prime() const { return is_prime; }
    std::vector<T> const& get_min_factor() const { return min_factor; }
    std::vector<int8_t> const& get_mu() const { return mu; }
    std::vector<T> const& get_phi() const { return phi; }
    std::vector<T> const& get_phi_sum() const { return phi_sum; }
};
};  // namespace sieve

template <int32_t MOD>
struct ModInt {
    int32_t value = 0;
    constexpr ModInt() = default;
    constexpr explicit ModInt(int64_t x)
        : value(as<int32_t>(((x % MOD) + MOD) % MOD)) {}
    constexpr ModInt& operator+=(ModInt const& other) {
        value += other.value;
        if (value >= MOD) {
            value -= MOD;
        }
        return *this;
    }
    constexpr ModInt& operator-=(ModInt const& other) {
        value += MOD - other.value;
        if (value >= MOD) {
            value -= MOD;
        }
        return *this;
    }
    constexpr ModInt& operator*=(ModInt const& other) {
        value = as<int32_t>(as<int64_t>(value) * other.value % MOD);
        return *this;
    }
    constexpr ModInt& operator/=(ModInt const& other) {
        return *this *= other.inv();
    }

    friend constexpr ModInt operator+(ModInt lhs, ModInt const& rhs) {
        return lhs += rhs;
    }
    friend constexpr ModInt operator-(ModInt lhs, ModInt const& rhs) {
        return lhs -= rhs;
    }
    friend constexpr ModInt operator*(ModInt lhs, ModInt const& rhs) {
        return lhs *= rhs;
    }
    friend constexpr ModInt operator/(ModInt lhs, ModInt const& rhs) {
        return lhs /= rhs;
    }
    constexpr ModInt operator-() const { return ModInt{} - *this; }
    friend constexpr bool operator==(ModInt const& lhs, ModInt const& rhs) {
        return lhs.value == rhs.value;
    }

    constexpr ModInt pow(int64_t exp) const {
        ModInt ret{1};
        ModInt base = *this;
        while (exp > 0) {
            if (exp & 1) {
                ret *= base;
            }
            base *= base;
            exp >>= 1;
        }
        return ret;
    }
    constexpr ModInt inv() const { return pow(MOD - 2); }

    friend std::ostream& operator<<(std::ostream& os, ModInt const& x) {
        return os << x.value;
    }
};

using mInt = ModInt<1'000'000'007>;

struct cpx {
    mInt real{0};
    mInt imag{0};
    constexpr cpx& operator+=(cpx const& other) {
        real += other.real;
        imag += other.imag;
        return *this;
    }
    constexpr cpx& operator-=(cpx const& other) {
        real -= other.real;
        imag -= other.imag;
        return *this;
    }
    constexpr cpx& operator*=(cpx const& other) {
        mInt new_real = real * other.real + mInt{5} * imag * other.imag;
        imag = real * other.imag + imag * other.real;
        real = new_real;
        return *this;
    }
    constexpr cpx& operator*=(mInt const& scalar) {
        real *= scalar;
        imag *= scalar;
        return *this;
    }
    friend constexpr cpx operator+(cpx lhs, cpx const& rhs) {
        return lhs += rhs;
    }
    friend constexpr cpx operator-(cpx lhs, cpx const& rhs) {
        return lhs -= rhs;
    }
    friend constexpr cpx operator*(cpx lhs, cpx const& rhs) {
        return lhs *= rhs;
    }
    friend constexpr cpx operator*(cpx lhs, mInt const& rhs) {
        return lhs *= rhs;
    }
    constexpr cpx pow(int64_t exp) const {
        cpx ret{.real = mInt{1}, .imag = mInt{0}};
        cpx base = *this;
        while (exp > 0) {
            if (exp & 1) {
                ret *= base;
            }
            base *= base;
            exp >>= 1;
        }
        return ret;
    }
    constexpr cpx inv() const {
        mInt norm = real * real - mInt{5} * imag * imag;
        mInt ni = norm.inv();
        return cpx{.real = real * ni, .imag = -imag * ni};
    }
};

#include <chrono>
#include <unordered_map>

class Solver {
    constexpr static int32_t MAX = 5'000'010;
    constexpr static int32_t MOD = 1'000'000'007;
    constexpr static mInt OwO{500'000'004};
    constexpr static cpx ONE{.real = mInt{1}, .imag = mInt{0}};
    constexpr static cpx PHI{.real = OwO, .imag = OwO};
    constexpr static cpx PHI_INV{.real = -OwO, .imag = OwO};

    sieve::LinearSieve<int32_t> sieve{MAX, MOD};
    std::vector<mInt> fact, inv_fact;
    std::vector<mInt> power;
    std::vector<cpx> partial_sum, poly_low;
    cpx c_0;
    int32_t n = 0, k = 0;

    mInt get_phisum(int32_t x) {
        static std::unordered_map<int32_t, mInt> big_phi;
        if (x < MAX) {
            return mInt{sieve.get_phi_sum()[x]};
        }
        if (big_phi.contains(x)) {
            return big_phi[x];
        }
        mInt res = mInt{x} * mInt{x + 1} * OwO;
        for (int32_t left = 2, right = 0; left <= x; left = right + 1) {
            int32_t _k = x / left;
            right = x / _k;
            res -= mInt{right - left + 1} * get_phisum(_k);
        }
        return big_phi[x] = res;
    }

    mInt get_sum(int32_t right) {
        if (right < k + 2) {
            return partial_sum[right].imag * mInt{2};
        }
        std::vector<mInt> suffix(k + 2);
        suffix[k + 1] = mInt{1};
        for (int32_t i = k; i >= 0; i--) {
            suffix[i] = suffix[i + 1] * mInt{right - i};
        }
        cpx poly;
        mInt pre{1};
        for (int32_t i = 0; i < k + 1; i++) {
            poly += poly_low[i] * (pre * suffix[i + 1]);
            pre *= mInt{right - i};
        }
        return (PHI.pow(right) * poly - c_0).imag * mInt{2};
    }
    mInt coprime_cnt(int32_t x) { return mInt{2} * get_phisum(x) - mInt{1}; }

public:
    void solve() {
        auto const& min_factor = sieve.get_min_factor();
        cin >> n >> k;
        // k = 100'000;
        fact.resize(k + 2, mInt{1});
        inv_fact.resize(k + 2, mInt{1});
        for (int32_t i = 1; i < k + 2; i++) {
            fact[i] = fact[i - 1] * mInt{i};
        }
        inv_fact[k + 1] = fact[k + 1].inv();
        for (int32_t i = k + 1; i >= 1; i--) {
            inv_fact[i - 1] = inv_fact[i] * mInt{i};
        }
        power.resize(MAX, mInt{0});
        power[1] = mInt{1};
        for (int32_t d = 2; d < MAX; d++) {
            power[d] = min_factor[d] == d
                           ? mInt{d}.pow(k)
                           : power[min_factor[d]] * power[d / min_factor[d]];
        }
        partial_sum.resize(k + 2);
        cpx phi_pow = ONE;
        for (int32_t i = 1; i < k + 2; i++) {
            phi_pow *= PHI;
            partial_sum[i] = partial_sum[i - 1] + phi_pow * power[i];
        }
        cpx num;
        cpx inv_pow = ONE;
        for (int32_t i = 0; i < k + 2; i++) {
            mInt coef = fact[k + 1] * inv_fact[i] * inv_fact[k + 1 - i];
            if ((k + 1 - i) & 1) {
                coef = -coef;
            }
            num += inv_pow * partial_sum[i] * coef;
            inv_pow *= PHI_INV;
        }
        c_0 = (cpx{} - num) * (PHI_INV - ONE).pow(k + 1).inv();
        poly_low.resize(k + 1);
        inv_pow = ONE;
        for (int32_t i = 0; i <= k; i++) {
            mInt $w$ = inv_fact[i] * inv_fact[k - i];
            if ((k - i) & 1) {
                $w$ = -$w$;
            }
            poly_low[i] = inv_pow * (partial_sum[i] + c_0) * $w$;
            inv_pow = inv_pow * PHI_INV;
        }

        int32_t right = std::min(n, MAX - 1);
        mInt res;
        mInt lower_sum;
        mInt fib{1};
        mInt fib_next{1};
        mInt temp;
        for (int32_t d = 1; d <= right; d++) {
            res += power[d] * fib * coprime_cnt(n / d);
            lower_sum += power[d] * fib;
            temp = fib + fib_next;
            fib = fib_next;
            fib_next = temp;
        }
        for (int32_t x = n / (right + 1); x > 0; x--) {
            mInt cur = get_sum(n / x);
            res += coprime_cnt(x) * (cur - lower_sum);
            lower_sum = cur;
        }
        cout << res;
    }
};

int main() {
    fastio();
    Solver solver;
    solver.solve();
    return 0;
}
