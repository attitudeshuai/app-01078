#ifndef GCD_SOLVER_HPP
#define GCD_SOLVER_HPP

#include <vector>
#include <algorithm>

/**
 * 高效求解：给定序列中所有不同 gcd(ai, aj) (i != j) 的个数
 * 
 * 算法思路（优化版）：
 * 1. 统计每个数的出现次数 cnt[x]
 * 2. 计算每个 g 的倍数出现次数 mul[g] = Σ cnt[k*g]
 * 3. 使用容斥原理：如果 mul[g] >= 2，且不存在更大的 g' (g'是g的倍数) 使得 mul[g'] >= 2 且所有 g 的倍数的数的 gcd > g
 * 4. 从大到小枚举 g，用 DP 方式判断 g 是否为有效 gcd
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

        std::vector<int> cnt(max_val + 1, 0);
        for (int x : arr) {
            if (x >= 1 && x <= max_val) {
                cnt[x]++;
            }
        }

        std::vector<long long> mul(max_val + 1, 0);
        for (int g = 1; g <= max_val; g++) {
            for (int m = g; m <= max_val; m += g) {
                mul[g] += cnt[m];
            }
        }

        // f[g] = gcd 是 g 的倍数的数对数量 = C(mul[g], 2)
        // h[g] = 恰好 gcd = g 的数对数量
        // h[g] = f[g] - sum(h[k*g]), k >= 2
        // 从大到小枚举 g，用容斥原理
        
        std::vector<long long> h(max_val + 1, 0);
        for (int g = max_val; g >= 1; g--) {
            long long c = mul[g];
            h[g] = c * (c - 1) / 2;
            for (int k = 2; k * g <= max_val; k++) {
                h[g] -= h[k * g];
            }
        }

        std::vector<int> result_gcds;
        for (int g = 1; g <= max_val; g++) {
            if (h[g] > 0) {
                result_gcds.push_back(g);
            }
        }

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
