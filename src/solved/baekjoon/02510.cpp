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

#include <bit>
#include <complex>
#include <cstdint>
#include <numbers>
#include <vector>

namespace fft {
using complex = std::complex<double>;
using std::conj;
template <typename T>
    requires std::is_integral_v<T>
class FFT {
    size_t cache_size = 1;
    std::vector<complex> roots;

    constexpr static double PI = std::numbers::pi_v<double>;
    constexpr static size_t NAIVE_THRESHOLD = 4096;
    constexpr static size_t NAIVE_SMALL = 32;

    static std::vector<T> naive(std::vector<T> const& lhs,
                                std::vector<T> const& rhs) {
        std::vector<T> ret(lhs.size() + rhs.size() - 1, 0);
        for (size_t i = 0; i < lhs.size(); i++) {
            if (lhs[i] == 0) {
                continue;
            }
            for (size_t j = 0; j < rhs.size(); j++) {
                ret[i + j] += lhs[i] * rhs[j];
            }
        }
        return ret;
    }

    void fill_roots(size_t n) {
        if (n <= cache_size) {
            return;
        }
        roots.resize(n);
        for (size_t k = cache_size; k < n; k <<= 1) {
            double step = PI / static_cast<double>(k);
            for (size_t j = 0; j < k; j++) {
                if (k > 1 && !(j & 1)) {
                    roots[k + j] = roots[(k + j) >> 1];
                    continue;
                }
                double ang = step * static_cast<double>(j);
                roots[k + j] = complex(std::cos(ang), std::sin(ang));
            }
        }
        cache_size = n;
    }

    static complex mul(complex lhs, complex rhs) {
        return {(lhs.real() * rhs.real()) - (lhs.imag() * rhs.imag()),
                (lhs.real() * rhs.imag()) + (lhs.imag() * rhs.real())};
    }

    static void butterfly(complex& u, complex& v) {
        complex diff = u - v;
        u += v;
        v = diff;
    }

    void fft(std::vector<complex>& data) {
        size_t n = data.size();
        if (n == 1) {
            return;
        }
        fill_roots(n);
        for (size_t k = n >> 1; k >= 1; k >>= 1) {
            for (size_t i = 0; i < n; i += (k << 1)) {
                butterfly(data[i], data[i + k]);
                for (size_t j = 1; j < k; j++) {
                    auto& u = data[i + j];
                    auto& v = data[i + j + k];
                    butterfly(u, v);
                    v = mul(v, roots[k + j]);
                }
            }
        }
    }

    void fft_inv(std::vector<complex>& data) {
        size_t n = data.size();
        if (n == 1) {
            return;
        }
        fill_roots(n);
        for (size_t k = 1; k < n; k <<= 1) {
            for (size_t i = 0; i < n; i += (k << 1)) {
                butterfly(data[i], data[i + k]);
                for (size_t j = 1; j < k; j++) {
                    auto& u = data[i + j];
                    auto& v = data[i + j + k];
                    v = mul(v, conj(roots[k + j]));
                    butterfly(u, v);
                }
            }
        }
        double inv_n = 1.0 / static_cast<double>(n);
        for (auto& elem : data) {
            elem *= inv_n;
        }
    }

public:
    std::vector<T> multiply(std::vector<T> const& lhs,
                            std::vector<T> const& rhs) {
        if (lhs.empty() || rhs.empty()) {
            return {};
        }
        if (lhs.size() > rhs.size()) {
            return multiply(rhs, lhs);
        }
        if (lhs.size() <= NAIVE_SMALL
            || lhs.size() * rhs.size() <= NAIVE_THRESHOLD) {
            return naive(lhs, rhs);
        }
        size_t res_size = lhs.size() + rhs.size() - 1;
        size_t n = 2;
        while (n < res_size) {
            n <<= 1;
        }
        std::vector<complex> data(n);
        for (size_t i = 0; i < lhs.size(); i++) {
            data[i].real(static_cast<double>(lhs[i]));
        }
        for (size_t i = 0; i < rhs.size(); i++) {
            data[i].imag(static_cast<double>(rhs[i]));
        }
        std::vector<T> ret(res_size);
        fft(data);
        for (size_t i = 0; i < n; i++) {
            data[i] = mul(data[i], data[i]);
        }
        fft_inv(data);
        for (size_t i = 0; i < res_size; i++) {
            ret[i] = static_cast<T>(std::lround(data[i].imag() * 0.5));
        }
        return ret;
    }
    std::vector<T> self_multiply(std::vector<T> const& vec) {
        if (vec.empty()) {
            return {};
        }
        if (vec.size() * vec.size() <= NAIVE_THRESHOLD) {
            return naive(vec, vec);
        }
        size_t ret_size = (2 * vec.size()) - 1;
        size_t n = 2;
        while (n < ret_size) {
            n <<= 1;
        }
        std::vector<complex> data(n);
        for (size_t i = 0; i < vec.size(); i++) {
            data[i] = complex(static_cast<double>(vec[i]), 0.0);
        }
        fft(data);
        for (size_t i = 0; i < n; i++) {
            data[i] = mul(data[i], data[i]);
        }
        fft_inv(data);
        std::vector<T> ret(ret_size);
        for (size_t i = 0; i < ret_size; i++) {
            ret[i] = static_cast<T>(std::lround(data[i].real()));
        }
        return ret;
    }
};
};  // namespace fft

namespace ntt {
template <uint32_t MOD = 0>
class Montgomery {
    constexpr static bool DYNAMIC = (MOD == 0);
    struct empty {};

    std::conditional_t<DYNAMIC, uint32_t, empty> mod_dyn;
    std::conditional_t<DYNAMIC, uint32_t, empty> mod_inv_dyn;
    std::conditional_t<DYNAMIC, uint32_t, empty> r2_dyn;

    constexpr static uint32_t calc_mod_inv(uint32_t m) {
        uint32_t inv = 1;
        for (int _ = 0; _ < 5; _++) {
            inv *= 2U - (m * inv);
        }
        return 0U - inv;
    }

    constexpr static uint32_t calc_r2(uint32_t m) {
        return static_cast<uint32_t>((0UL - m) % m % m);
    }

public:
    Montgomery()
        requires(!DYNAMIC)
    = default;
    explicit Montgomery(uint32_t m)
        requires DYNAMIC
        : mod_dyn(m), mod_inv_dyn(calc_mod_inv(m)), r2_dyn(calc_r2(m)) {}

    constexpr uint32_t mod() const {
        if constexpr (DYNAMIC) {
            return mod_dyn;
        } else {
            return MOD;
        }
    }
    constexpr uint32_t mod_inv() const {
        if constexpr (DYNAMIC) {
            return mod_inv_dyn;
        } else {
            return calc_mod_inv(MOD);
        }
    }
    constexpr uint32_t r2() const {
        if constexpr (DYNAMIC) {
            return r2_dyn;
        } else {
            return calc_r2(MOD);
        }
    }

    uint32_t reduce(uint64_t x) const {
        auto t = static_cast<uint32_t>(x) * mod_inv();
        auto r = static_cast<uint32_t>((x + (static_cast<uint64_t>(t) * mod()))
                                       >> 32);
        return r - (r >= mod() ? mod() : 0);
    }

    uint32_t reduce_lazy(uint64_t x) const {
        auto t = static_cast<uint32_t>(x) * mod_inv();
        return static_cast<uint32_t>((x + (static_cast<uint64_t>(t) * mod()))
                                     >> 32);
    }

    uint32_t mul(uint32_t lhs, uint32_t rhs) const {
        return reduce(static_cast<uint64_t>(lhs) * rhs);
    }

    uint32_t mul_lazy(uint32_t lhs, uint32_t rhs) const {
        return reduce_lazy(static_cast<uint64_t>(lhs) * rhs);
    }

    uint32_t to_mont(uint32_t x) const { return mul(x, r2()); }

    uint32_t from_mont(uint32_t x) const { return reduce(x); }
};

template <uint32_t MOD = 0>
class NTT {
    constexpr static bool DYNAMIC = (MOD == 0);
    struct empty {};
    std::conditional_t<DYNAMIC, uint32_t, empty> mod_dyn;

    constexpr uint32_t mod() const {
        if constexpr (DYNAMIC) {
            return mod_dyn;
        } else {
            return MOD;
        }
    }

    constexpr uint32_t mod_2() const { return mod() << 1; }
    constexpr size_t max_len() const {
        uint32_t x = mod() - 1;
        return x & (0U - x);
    }

    constexpr static size_t NAIVE_THRESHOLD = 4096;
    constexpr static size_t NAIVE_SMALL = 32;
    constexpr static size_t NAIVE_BATCH = 16;

    std::vector<uint32_t> naive(std::vector<uint32_t> const& lhs,
                                std::vector<uint32_t> const& rhs) const {
        std::vector<uint32_t> ret(lhs.size() + rhs.size() - 1);
        std::vector<uint32_t> rhs_norm(rhs.size());
        for (size_t j = 0; j < rhs_norm.size(); ++j) {
            rhs_norm[j] = rhs[j] < mod() ? rhs[j] : rhs[j] % mod();
        }
        std::vector<uint64_t> ret_64(ret.size());
        for (size_t i = 0; i < lhs.size(); i++) {
            uint64_t x = lhs[i] < mod() ? lhs[i] : lhs[i] % mod();
            if (x != 0) {
                for (size_t j = 0; j < rhs_norm.size(); j++) {
                    ret_64[i + j] += x * rhs_norm[j];
                }
            }
            if (((i + 1) & (NAIVE_BATCH - 1)) == 0 && i + 1 < lhs.size()) {
                for (size_t k = i + 1; k < i + rhs.size(); k++) {
                    ret_64[k] %= mod();
                }
            }
        }
        for (size_t i = 0; i < ret.size(); i++) {
            ret[i] = static_cast<uint32_t>(ret_64[i] % mod());
        }
        return ret;
    }

    Montgomery<MOD> mont;
    size_t cache_size = 1;
    uint32_t primitive_root;
    std::vector<uint32_t> roots;

    void fill_roots(size_t n) {
        if (n <= cache_size) {
            return;
        }
        if (n > max_len()) {
            exit(-1);
        }
        roots.resize(n);
        for (size_t k = cache_size; k < n; k <<= 1) {
            uint32_t root = pow(primitive_root,
                                (mod() - 1) / static_cast<uint32_t>(k << 1));
            uint32_t root_m = mont.to_mont(root);
            roots[k] = mont.to_mont(1);
            for (size_t j = 1; j < k; j++) {
                roots[k + j] = mont.mul(roots[k + j - 1], root_m);
            }
        }
        cache_size = n;
    }

    uint32_t pow(uint32_t base, uint32_t exp) const {
        uint32_t ret_m = mont.to_mont(1);
        uint32_t base_m = mont.to_mont(base);
        while (exp) {
            if (exp & 1) {
                ret_m = mont.mul(ret_m, base_m);
            }
            base_m = mont.mul(base_m, base_m);
            exp >>= 1;
        }
        return mont.from_mont(ret_m);
    }

    uint32_t find_primitive_root() const {
        if (mod() == 998'244'353 || mod() == 469'762'049
            || mod() == 167'772'161) {
            return 3;
        }
        std::vector<uint32_t> factors;
        uint32_t phi = mod() - 1;
        uint32_t rem = phi;
        for (uint32_t i = 2; i * i <= rem; i++) {
            if (rem % i == 0) {
                factors.emplace_back(i);
                while (rem % i == 0) {
                    rem /= i;
                }
            }
        }
        if (rem > 1) {
            factors.emplace_back(rem);
        }
        for (uint32_t i = 2; i < mod(); i++) {
            bool is_primitive = true;
            for (uint32_t factor : factors) {
                if (pow(i, phi / factor) == 1) {
                    is_primitive = false;
                    break;
                }
            }
            if (is_primitive) {
                return i;
            }
        }
        return 2;
    }

    void butterfly_lazy(uint32_t& u, uint32_t& v) const {
        uint32_t sum = u + v;
        uint32_t diff = u + mod_2() - v;
        u = sum >= mod_2() ? sum - mod_2() : sum;
        v = diff;
    }

    void butterfly(uint32_t& u, uint32_t& v) const {
        butterfly_lazy(u, v);
        v -= (v >= mod_2()) ? mod_2() : 0;
    }

    void ntt(std::vector<uint32_t>& data) {
        size_t n = data.size();
        for (size_t k = n >> 1; k > 1; k >>= 1) {
            for (size_t i = 0; i < n; i += (k << 1)) {
                butterfly(data[i], data[i + k]);
                for (size_t j = 1; j < k; j++) {
                    auto& u = data[i + j];
                    auto& v = data[i + j + k];
                    butterfly_lazy(u, v);
                    v = mont.mul_lazy(v, roots[k + j]);
                }
            }
        }
        for (size_t i = 0; i < n; i += 2) {
            butterfly(data[i], data[i + 1]);
        }
    }

    void ntt_inv(std::vector<uint32_t>& data) {
        size_t n = data.size();
        for (size_t i = 0; i < n; i += 2) {
            butterfly(data[i], data[i + 1]);
        }
        for (size_t k = 2; k < n; k <<= 1) {
            for (size_t i = 0; i < n; i += (k << 1)) {
                butterfly(data[i], data[i + k]);
                for (size_t j = 1; j < k; j++) {
                    auto& u = data[i + j];
                    auto& v = data[i + j + k];
                    v = mont.mul_lazy(v, mod() - roots[(k << 1) - j]);
                    butterfly(u, v);
                }
            }
        }
        auto inv_n = static_cast<uint32_t>(
            (uint64_t{1} << (64 - std::countr_zero(n))) % mod());
        for (auto& elem : data) {
            elem = mont.mul(elem, inv_n);
        }
    }

public:
    NTT()
    requires(!DYNAMIC) : mont(), primitive_root(find_primitive_root()) {}

    explicit NTT(uint32_t m)
        requires DYNAMIC
        : mod_dyn(m), mont(m), primitive_root(find_primitive_root()) {}

    constexpr uint32_t get_mod() const {
        if constexpr (DYNAMIC) {
            return mod_dyn;
        } else {
            return MOD;
        }
    }

    std::vector<uint32_t> multiply(std::vector<uint32_t> const& lhs,
                                   std::vector<uint32_t> const& rhs) {
        if (lhs.empty() || rhs.empty()) {
            return {};
        }
        if (lhs.size() > rhs.size()) {
            return multiply(rhs, lhs);
        }
        if (lhs.size() <= NAIVE_SMALL
            || lhs.size() * rhs.size() <= NAIVE_THRESHOLD) {
            return naive(lhs, rhs);
        }
        size_t res_size = lhs.size() + rhs.size() - 1;
        size_t n = 2;
        while (n < res_size) {
            n <<= 1;
        }
        fill_roots(n);
        std::vector<uint32_t> lhs_data(n);
        std::vector<uint32_t> rhs_data(n);
        for (size_t i = 0; i < lhs.size(); i++) {
            lhs_data[i] = lhs[i] % mod();
        }
        for (size_t i = 0; i < rhs.size(); i++) {
            rhs_data[i] = rhs[i] % mod();
        }
        ntt(lhs_data);
        ntt(rhs_data);
        for (size_t i = 0; i < n; i++) {
            lhs_data[i] = mont.mul_lazy(lhs_data[i], rhs_data[i]);
        }
        ntt_inv(lhs_data);
        lhs_data.resize(res_size);
        return lhs_data;
    }

    std::vector<uint32_t> self_multiply(std::vector<uint32_t> const& vec) {
        if (vec.empty()) {
            return {};
        }
        if (vec.size() * vec.size() <= NAIVE_THRESHOLD) {
            return naive(vec, vec);
        }
        size_t res_size = (2 * vec.size()) - 1;
        size_t n = 2;
        while (n < res_size) {
            n <<= 1;
        }
        fill_roots(n);
        std::vector<uint32_t> data(n);
        for (size_t i = 0; i < vec.size(); i++) {
            data[i] = vec[i] % mod();
        }
        ntt(data);
        for (size_t i = 0; i < n; i++) {
            data[i] = mont.mul_lazy(data[i], data[i]);
        }
        ntt_inv(data);
        data.resize(res_size);
        return data;
    }
};
};  // namespace ntt

#include <algorithm>
#include <print>

class Solver {
    // fft::FFT<int32_t> fft;
    // constexpr static uint32_t MOD = 998'244'353;
    constexpr static uint32_t MOD = 469'762'049;

    ntt::NTT<MOD> ntt;
    uint32_t t = 0, n = 0, m1 = 0, m2 = 0;
    std::vector<uint32_t> read(uint32_t x) {
        std::vector<uint32_t> ret = {1};
        ret.reserve(x + 1);
        while (x--) {
            cin >> t;
            ret.resize(ret.size() + t);
            ret.back() = 1;
        }
        return ret;
    }
    std::pair<std::vector<uint32_t>, uint32_t> match(
        std::vector<uint32_t> const& text, std::vector<uint32_t> const& pat,
        uint32_t m) {
        if (text.size() < pat.size()) {
            return {};
        }
        // auto res = fft.multiply(text, pat);
        auto res = ntt.multiply(text, pat);
        size_t offset = pat.size() - 1;
        uint32_t cnt = 0;
        for (size_t i = offset; i < text.size(); i++) {
            res[i - offset] = (res[i] == m + 1);
            cnt += res[i - offset];
        }
        res.resize(text.size() - offset);
        return {std::move(res), cnt};
    }

public:
    void solve() {
        cin >> n;
        while (cin >> n) {
            auto text = read(n);
            cin >> m1;
            auto pat1 = read(m1);
            cin >> m2;
            auto pat2 = read(m2);
            std::ranges::reverse(text);
            auto [pol1, cnt1] = match(text, pat1, m1);
            auto [pol2, cnt2] = match(text, pat2, m2);
            size_t num = 1;
            uint32_t max = 0;
            std::ranges::reverse(pol2);
            auto mul = ntt.multiply(pol1, pol2);
            for (size_t i = text.size(); i < mul.size(); i++) {
                if (mul[i] > max) {
                    max = mul[i];
                    num = i + 1 - text.size();
                }
            }
            // std::cerr << std::format("pol1 {}\npol2 {}\nmul {}\n", pol1.size(),
            //                          pol2.size(), mul.size());
            std::println("{} {} {} {}", cnt1, cnt2, num, max);
        }
    }
};

int main() {
    fastio();
    Solver solver;
    solver.solve();
    return 0;
}
