#include <iostream>
#include <vector>
#include <cassert>

class Solution {
public:
    int fib(int n) {
        if (n <= 1) {
            return n;               // F(0)=0, F(1)=1
        }

        int prev2 = 0;              // F(i-2)
        int prev1 = 1;              // F(i-1)

        for (int i = 2; i <= n; ++i) {
            int cur = prev1 + prev2;
            prev2 = prev1;
            prev1 = cur;
        }

        return prev1;
    }
};

// 朴素递归，仅用于小范围交叉验证
int fibRef(int n) {
    if (n <= 1) return n;
    return fibRef(n - 1) + fibRef(n - 2);
}

int main() {
    Solution sol;

    // 已知斐波那契表 F(0)..F(30)
    const std::vector<int> expected = {
        0, 1, 1, 2, 3, 5, 8, 13, 21, 34,
        55, 89, 144, 233, 377, 610, 987, 1597, 2584, 4181,
        6765, 10946, 17711, 28657, 46368, 75025, 121393, 196418,
        317811, 514229, 832040
    };

    bool allPass = true;

    // 1. 对照已知表，覆盖全部约束范围 0..30
    for (int n = 0; n <= 30; ++n) {
        int got = sol.fib(n);
        bool ok = (got == expected[n]);
        allPass = allPass && ok;
        std::cout << "n=" << n
                  << "  got=" << got
                  << "  expected=" << expected[n]
                  << (ok ? "  PASS" : "  FAIL") << '\n';
    }

    // 2. 用 assert 锁定题目示例和边界
    assert(sol.fib(0) == 0);
    assert(sol.fib(1) == 1);
    assert(sol.fib(2) == 1);
    assert(sol.fib(4) == 3);
    assert(sol.fib(10) == 55);
    assert(sol.fib(30) == 832040);

    // 3. 与递归参考实现交叉验证 0..20
    for (int n = 0; n <= 20; ++n) {
        assert(sol.fib(n) == fibRef(n));
    }

    std::cout << (allPass ? "\nALL TESTS PASSED\n" : "\nSOME TESTS FAILED\n");
    return allPass ? 0 : 1;
}