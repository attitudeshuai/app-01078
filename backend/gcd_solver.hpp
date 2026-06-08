#ifndef GCD_SOLVER_HPP
#define GCD_SOLVER_HPP

#include <vector>
#include <algorithm>

/**
 * 高效求解：给定序列中所有不同 gcd(ai, aj) (i != j) 的个数
 *
 * 算法思路（莫比乌斯式容斥）：
 * 1. 统计每个数的出现次数 cnt[x]
 * 2. 计算每个 g 的倍数出现次数 mul[g] = Σ cnt[k*g]
 * 3. pairs_at_least[g] = C(mul[g], 2) 表示 gcd 至少为 g 的无序对数
 * 4. 从大到小枚举 g：exact[g] = pairs_at_least[g] - Σ_{k>=2} exact[k*g]
 *    若 exact[g] > 0，则 g 是某对元素的精确 gcd 值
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
        // 调用方需保证元素值 >= 1，max_val 来自 arr，因此无需额外上界判断
        std::vector<int> cnt(max_val + 1, 0);
        for (int x : arr) {
            cnt[x]++;
        }

        // mul[g] = g 的倍数在数组中出现的总次数
        std::vector<int> mul(max_val + 1, 0);
        for (int g = 1; g <= max_val; g++) {
            for (int m = g; m <= max_val; m += g) {
                mul[g] += cnt[m];
            }
        }

        // exact[g] = 数组中 gcd 恰好为 g 的无序对数
        // 通过容斥：exact[g] = C(mul[g], 2) - Σ_{k>=2} exact[k*g]
        // n <= 2e5，C(mul[g], 2) 最大约 2e10，需要 long long
        std::vector<long long> exact(max_val + 1, 0);
        std::vector<int> result_gcds;

        for (int g = max_val; g >= 1; g--) {
            long long m = mul[g];
            if (m < 2) continue;

            long long pairs = m * (m - 1) / 2;
            for (int k = 2 * g; k <= max_val; k += g) {
                pairs -= exact[k];
            }
            exact[g] = pairs;

            if (pairs > 0) {
                result_gcds.push_back(g);
            }
        }

        std::sort(result_gcds.begin(), result_gcds.end());
        return {static_cast<int>(result_gcds.size()), result_gcds};
    }
};

#endif // GCD_SOLVER_HPP
