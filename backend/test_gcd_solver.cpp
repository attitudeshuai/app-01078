// 边界测试：GcdSolver::solve
// 编译：g++ -std=c++17 -O2 -o test_gcd_solver test_gcd_solver.cpp
#include "gcd_solver.hpp"
#include <iostream>
#include <vector>
#include <string>
#include <sstream>

static int g_pass = 0;
static int g_fail = 0;

static std::string vec_to_str(const std::vector<int>& v) {
    std::ostringstream oss;
    oss << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i) oss << ",";
        oss << v[i];
    }
    oss << "]";
    return oss.str();
}

static bool is_sorted_asc(const std::vector<int>& v) {
    for (size_t i = 1; i < v.size(); ++i) {
        if (v[i] < v[i - 1]) return false;
    }
    return true;
}

static void run_case(const std::string& name,
                     const std::vector<int>& arr,
                     int expect_count,
                     const std::vector<int>& expect_gcds) {
    auto r = GcdSolver::solve(arr);
    bool ok = (r.count == expect_count) && (r.distinct_gcds == expect_gcds) && is_sorted_asc(r.distinct_gcds);
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name
              << " | input=" << vec_to_str(arr)
              << " | got count=" << r.count
              << " gcds=" << vec_to_str(r.distinct_gcds)
              << " | expect count=" << expect_count
              << " gcds=" << vec_to_str(expect_gcds)
              << std::endl;
    if (ok) ++g_pass; else ++g_fail;
}

int main() {
    // 空数组：应返回 0，空 gcds
    run_case("empty_array", {}, 0, {});

    // 原 bug 用例
    run_case("bug_repro_6_10_15", {6, 10, 15}, 3, {2, 3, 5});

    // n=1：应返回 0，空数组
    run_case("n_eq_1", {7}, 0, {});

    // n=2：单对，gcd=4
    run_case("n_eq_2_basic", {8, 12}, 1, {4});

    // n=2：互质对
    run_case("n_eq_2_coprime", {7, 9}, 1, {1});

    // 全重复元素 [5,5,5]：所有对的 gcd 都是 5
    run_case("all_duplicate_5", {5, 5, 5}, 1, {5});

    // 全重复元素 [1,1,1,1]
    run_case("all_duplicate_1", {1, 1, 1, 1}, 1, {1});

    // 两两互质 [2,3,5,7]：所有对的 gcd 都是 1
    run_case("pairwise_coprime", {2, 3, 5, 7}, 1, {1});

    // 倍数链 [2,4,8]：gcd 集合 = {2,4} （gcd(2,4)=2, gcd(2,8)=2, gcd(4,8)=4）
    run_case("multiple_chain", {2, 4, 8}, 2, {2, 4});

    // 含 1 的数组：只要有 1 与任何其它数配对就得 1
    run_case("contains_1", {1, 6, 10, 15}, 4, {1, 2, 3, 5});

    // 上界值
    run_case("max_value", {10000000, 5000000}, 1, {5000000});

    // 重复 + 互质混合 [2,2,3]：gcd(2,2)=2, gcd(2,3)=1
    run_case("dup_and_coprime", {2, 2, 3}, 2, {1, 2});

    // 单种素数倍数 [3,9,27]：gcd(3,9)=3, gcd(3,27)=3, gcd(9,27)=9
    run_case("prime_powers", {3, 9, 27}, 2, {3, 9});

    std::cout << "\n==== Summary: " << g_pass << " passed, " << g_fail << " failed ====" << std::endl;
    return g_fail == 0 ? 0 : 1;
}
