#include <iostream>
#include <string>
#include <cassert>

class Solution {
public:
    bool isPalindrome(const std::string &s) {
        int i = 0;
        int j = static_cast<int>(s.size()) - 1;

        while (i < j) {
            if (!isAlnum(s[i])) { ++i; continue; }
            if (!isAlnum(s[j])) { --j; continue; }
            if (toLower(s[i]) != toLower(s[j])) { return false; }

            ++i;
            --j;
        }
        return true;
    }

private:
    bool isAlnum(char c) {
        return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
    }

    char toLower(char c) {
        return (c >= 'A' && c <= 'Z') ? static_cast<char>(c - 'A' + 'a') : c;
    }
};

// ---------------- 测试函数 ----------------

static void test(const std::string& s, bool expected) {
    Solution sol;
    bool got = sol.isPalindrome(s);
    std::cout << "s = \"" << s << "\" -> " << (got ? "True" : "False")
              << " (expected " << (expected ? "True" : "False") << ")\n";
    assert(got == expected && "Test failed!");
}

int main() {
    // 题目示例
    test("A man, a plan, a canal: Panama", true);
    test("race a car", false);
    test(" ", true);

    // 边界用例
    test("", true);                       // 空串
    test("a", true);                      // 单字符
    test("ab", false);
    test("aa", true);
    test("0P", false);                    // 数字 vs 字母（'0' != 'p'）
    test("Aa", true);                     // 忽略大小写
    test(".,;", true);                    // 全非字母数字 -> 空 -> 回文
    test("12321", true);
    test("12321a", false);
    test("a1b2b1a", true);

    // 规模测试（约束上限 2*10^5）
    {
        std::string big(200000, 'a');
        Solution sol;
        assert(sol.isPalindrome(big) == true);
        big.back() = 'b';
        assert(sol.isPalindrome(big) == false);
        std::cout << "n = 200000 -> OK\n";
    }

    std::cout << "\nAll tests passed.\n";
    return 0;
}