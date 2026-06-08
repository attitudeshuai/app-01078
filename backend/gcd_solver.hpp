#ifndef GCD_SOLVER_HPP
#define GCD_SOLVER_HPP

#include <vector>
#include <algorithm>

/**
 * 高效求解：给定序列中所有不同 gcd(ai, aj) (i != j) 的个数
 * 
 * 算法思路（容斥原理）：
 * 1. 统计每个数的出现次数 cnt[x]
 * 2. 计算每个 g 的倍数出现次数 mul[g] = Σ cnt[k*g]
 * 3. 计算 C(mul[g], 2) = mul[g] * (mul[g]-1) / 2，即 gcd 为 g 的倍数的数对数目
 * 4. 从大到小枚举 g，f[g] = C(mul[g], 2) - Σ f[k*g] (k > 1)，即恰好以 g 为 gcd 的数对数目
 * 5. 如果 f[g] > 0，说明 g 是一个有效的不同 gcd 值
 * 
 * 时间复杂度：O(M log M)
 * 空间复杂度：O(M)
 */
class GcdSolver {
public:
    struct Result {
        int count;
        std::vector<int> distinct_gcds;
    };

    static Result solve(const std::vector<int>& arr) {
        if (arr.size() < 2) {
            return {0, {}};
        }

        int max_val = *std::max_element(arr.begin(), arr.end());

        // cnt[i] = 值 i 在数组中出现的次数
        std::vector<int> cnt(max_val + 1, 0);
        for (int x : arr) {
            if (x >= 1 && x <= max_val) {
                cnt[x]++;
            }
        }

        // mul[g] = g 的倍数在数组中出现的总次数
        std::vector<int> mul(max_val + 1, 0);
        for (int g = 1; g <= max_val; g++) {
            for (int m = g; m <= max_val; m += g) {
                mul[g] += cnt[m];
            }
        }

        // f[g] = 恰好以 g 为 gcd 的数对数目
        std::vector<long long> f(max_val + 1, 0);
        std::vector<int> result_gcds;

        // 从大到小枚举 g，使用容斥原理计算 f[g]
        for (int g = max_val; g >= 1; g--) {
            if (mul[g] < 2) {
                f[g] = 0;
                continue;
            }

            // C(mul[g], 2) = 所有 gcd 是 g 的倍数的数对数目
            f[g] = static_cast<long long>(mul[g]) * (mul[g] - 1) / 2;

            // 减去所有 gcd 是 g 的倍数且大于 g 的数对数目
            for (int k = 2 * g; k <= max_val; k += g) {
                f[g] -= f[k];
            }

            // 如果 f[g] > 0，说明存在至少一对数的 gcd 恰好为 g
            if (f[g] > 0) {
                result_gcds.push_back(g);
            }
        }

        std::sort(result_gcds.begin(), result_gcds.end());
        return {static_cast<int>(result_gcds.size()), result_gcds};
    }

private:
    static int gcd(int a, int b) {
        while (b) {
            a %= b;
            std::swap(a, b);
        }
        return a;
    }
};

#endif // GCD_SOLVER_HPP
