/*==== Copyright 2025 Azruine ====*/

#include <cstdint>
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