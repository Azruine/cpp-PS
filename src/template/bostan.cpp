#include <cstdint>
#include <vector>

namespace bostan {
template <typename Conv>
class BostanMori {
    using poly = std::vector<uint32_t>;
    Conv& conv;
    static poly extract(poly const& src, size_t parity) {
        poly ret;
        ret.reserve((src.size() + 1 - parity) >> 1);
        for (size_t i = parity; i < src.size(); i += 2) {
            ret.emplace_back(src[i]);
        }
        return ret;
    }

public:
    explicit BostanMori(Conv& _conv) : conv(_conv) {}
    uint32_t nth_coef(poly p, poly q, uint64_t n) {
        // q[0] == 1
        uint32_t mod = conv.get_mod();
        poly q_neg;
        while (n && !p.empty()) {
            q_neg = q;
            for (size_t i = 1; i < q.size(); i += 2) {
                q_neg[i] = q[i] ? mod - q[i] : 0;
            }
            p = extract(conv.multiply(p, q_neg), n & 1);
            n >>= 1;
            if (n) {
                q = extract(conv.multiply(q, q_neg), 0);
            }
        }
        return p.empty() ? 0 : p[0];
    }
    uint32_t nth_term(poly const& init, poly const& coef, uint64_t n) {
        // init sz == coef sz
        size_t k = coef.size();
        if (n < k) {
            return init[n];
        }
        poly q(k + 1);
        q[0] = 1;
        for (size_t i = 0; i < k; i++) {
            q[i + 1] = coef[i] ? conv.get_mod() - coef[i] : 0;
        }
        auto p = conv.multiply(init, q);
        p.resize(k);
        return nth_coef(std::move(p), std::move(q), n);
    }
};
};  // namespace bostan