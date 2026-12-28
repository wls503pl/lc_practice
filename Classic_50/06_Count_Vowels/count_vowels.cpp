#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int countVowels(const string& s, const string& vowels = "aeiou") {
        vector<char> vs;

        for (auto ch : vowels) {
            vs.emplace_back(ch);
            vs.emplace_back(static_cast<char>(toupper(static_cast<unsigned char>(ch))));
        }

        int count = 0;
        for (const auto& c : s) {
            if (find(vs.begin(), vs.end(), c) != vs.end()) ++count;
        }

        return count;
    }
};

int main() {
    Solution sol;

    // 示例用例
    assert(sol.countVowels("hello world") == 3);
    assert(sol.countVowels("AEIOU") == 5);

    // 边界用例
    assert(sol.countVowels("") == 0);          // 空串
    assert(sol.countVowels("xyz") == 0);       // 无元音
    assert(sol.countVowels("a") == 1);         // 单个元音
    assert(sol.countVowels("A") == 1);         // 单个大写元音
    assert(sol.countVowels("b") == 0);         // 单个辅音
    assert(sol.countVowels("aeiouAEIOU") == 10);

    // 重复元音都计数
    assert(sol.countVowels("aaaa") == 4);
    assert(sol.countVowels("AaAa") == 4);

    // 混合大小写
    assert(sol.countVowels("Hello World") == 3);
    assert(sol.countVowels("The Quick Brown Fox") == 5);

    // 可打印 ASCII 里的符号/数字不误判
    assert(sol.countVowels("123!@#$%^&*()") == 0);
    assert(sol.countVowels("a1e2i3o4u5") == 5);

    // 自定义元音集合：把 y 也算元音
    assert(sol.countVowels("rhythm", "aeiouy") == 1);
    assert(sol.countVowels("rhythmY", "aeiouy") == 2);  // Y 也被 toupper 成元音

    // 空元音集合
    assert(sol.countVowels("hello", "") == 0);

    // 长字符串压力测试（10^5）
    string big(100000, 'a');
    assert(sol.countVowels(big) == 100000);

    string mixed;
    mixed.reserve(100000);
    for (int i = 0; i < 100000; ++i) mixed.push_back(i % 2 ? 'a' : 'b');
    assert(sol.countVowels(mixed) == 50000);

    cout << "All tests passed!\n";
    return 0;
}
