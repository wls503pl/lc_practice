#include <iostream>
#include <string>

class Solution {
public:
    [[nodiscard]] std::string reverseString(std::string &s) const {
        int left = 0;
        int right = static_cast<int>(s.size()) - 1;

        while (left < right) {
            char temp = s[left];
            s[left] = s[right];
            s[right] = temp;

            ++left;
            --right;
        }

        return s;
    }
};

int main() {
    Solution solution;

    std::string s1 = "hello";
    std::cout << solution.reverseString(s1) << '\n';  // olleh

    std::string s2 = "Hannah";
    std::cout << solution.reverseString(s2) << '\n';  // hannaH

    return 0;
}