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
 * 3. 从大到小枚举 g，用容斥原理计算 GCD 恰好为 g 的对数：
 *    pairs(g) = C(mul[g], 2) - Σ pairs(g')，其中 g' 是 g 的倍数且 g' > g
 * 4. 若 pairs(g) > 0，则 g 是一个有效的不同 GCD 值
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

        std::vector<int> result_gcds;

        std::vector<long long> pairs_with_gcd(max_val + 1, 0);

        for (int g = max_val; g >= 1; g--) {
            if (mul[g] < 2) continue;

            long long total = (long long)mul[g] * (mul[g] - 1) / 2;

            long long sub = 0;
            for (int m = 2 * g; m <= max_val; m += g) {
                sub += pairs_with_gcd[m];
            }

            pairs_with_gcd[g] = total - sub;

            if (pairs_with_gcd[g] > 0) {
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
