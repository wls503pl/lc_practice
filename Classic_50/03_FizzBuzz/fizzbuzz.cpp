#include <string>
#include <string_view>
#include <charconv>
#include <cassert>
#include <vector>
#include <iostream>

class Solution {
public:
    std::vector<std::string> fizzBuzz(int n) {
        std::vector<std::string> result;
        result.reserve(n);

        static constexpr std::string_view FIZZ = "Fizz";
        static constexpr std::string_view BUZZ = "Buzz";
        static constexpr std::string_view FIZZBUZZ = "FizzBuzz";

        for (int i = 1; i <= n; ++i) {
            if (!(i % 15)) {
                result.emplace_back(FIZZBUZZ);
            } else if (!(i % 3)) {
                result.emplace_back(FIZZ);
            } else if (!(i % 5)) {
                result.emplace_back(BUZZ);
            } else {
                char buf[16];

                // C++17 Feature
                auto [ptr, err] = std::to_chars(buf, buf + sizeof(buf), i);
                result.emplace_back(buf, ptr);
            }
        }
        return result;
    }
};

// ---------------- 测试函数 ----------------

static void printResult(const std::vector<std::string>& v) {
    std::cout << "[";
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (i) std::cout << ", ";
        std::cout << '"' << v[i] << '"';
    }
    std::cout << "]\n";
}

static void test(int n, const std::vector<std::string>& expected) {
    Solution sol;
    auto got = sol.fizzBuzz(n);
    std::cout << "n = " << n << " -> ";
    printResult(got);
    assert(got == expected && "Test failed!");
}

int main() {
    // Example 1
    test(5, {"1", "2", "Fizz", "4", "Buzz"});

    // Example 2
    test(15, {
        "1", "2", "Fizz", "4", "Buzz",
        "Fizz", "7", "8", "Fizz", "Buzz",
        "11", "Fizz", "13", "14", "FizzBuzz"
    });

    // 边界用例
    test(1, {"1"});
    test(3, {"1", "2", "Fizz"});
    test(15, {
        "1", "2", "Fizz", "4", "Buzz",
        "Fizz", "7", "8", "Fizz", "Buzz",
        "11", "Fizz", "13", "14", "FizzBuzz"
    });

    // 大规模性能冒烟测试（不校验内容，只验证不崩溃）
    {
        Solution sol;
        auto big = sol.fizzBuzz(10000);
        assert(big.size() == 10000);
        assert(big[0] == "1");
        assert(big[2] == "Fizz");
        assert(big[4] == "Buzz");
        assert(big[14] == "FizzBuzz");
        assert(big[9999] == "Buzz");   // 10000 可被 5 整除
        std::cout << "n = 10000 -> (size = " << big.size() << ") OK\n";
    }

    std::cout << "\nAll tests passed.\n";
    return 0;
}