#include <cstddef>
#include <cstdint>
#include <vector>

namespace recurrence {
using poly = std::vector<uint32_t>;
inline uint32_t pow(uint32_t _base, uint32_t exp, uint32_t const MOD) {
    uint64_t ret = 1;
    uint64_t base = _base;
    while (exp > 0) {
        if (exp & 1) {
            ret = (ret * base) % MOD;
        }
        base = (base * base) % MOD;
        exp >>= 1;
    }
    return static_cast<uint32_t>(ret);
}
inline uint32_t inv(uint32_t base, uint32_t const MOD) {
    return pow(base, MOD - 2, MOD);
}

inline poly berlekamp_massey(poly const& seq, uint32_t mod) {
    poly cur = {1}, backup = {1}, prev;
    size_t len = 0, shift = 1;
    uint64_t inv_last = 1;
    for (size_t i = 0; i < seq.size(); i++) {
        uint32_t disc = 0;
        for (size_t j = 0; j <= len; j++) {
            disc = ((static_cast<uint64_t>(cur[j]) * seq[i - j]) + disc) % mod;
        }
        if (disc == 0) {
            shift += 1;
            continue;
        }
        bool grow = 2 * len <= i;
        if (grow) {
            prev = cur;
        }
        uint64_t scale = (disc * inv_last) % mod;
        if (cur.size() < backup.size() + shift) {
            cur.resize(backup.size() + shift);
        }
        for (size_t j = 0; j < backup.size(); j++) {
            auto& x = cur[j + shift];
            uint32_t y = (scale * backup[j]) % mod;
            x = x >= y ? x - y : mod - (y - x);
        }
        if (grow) {
            len = i + 1 - len;
            backup.swap(prev);
            inv_last = inv(disc, mod);
            shift = 1;
        } else {
            shift += 1;
        }
    }
    cur.erase(cur.begin());
    for (auto& coef : cur) {
        if (coef != 0) {
            coef = mod - coef;
        }
    }
    return cur;
}
};  // namespace recurrence
