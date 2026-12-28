#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int secondLargest(const vector<int> &nums) {
        long long largest = LLONG_MIN;
        long long second = LLONG_MIN;

        for (const auto& x : nums) {
            if (x > largest) {
                second = largest;
                largest = x;
            } else if (x < largest && x > second) {
                second = x;
            }
        }

        return (second == LLONG_MIN) ? -1 : static_cast<int>(second);
    }
};

int main() {
    Solution sol;

    vector<int> nums1 = {3, 1, 4, 1, 5, 9};
    cout << sol.secondLargest(nums1) << '\n';  // 5

    vector<int> nums2 = {7, 7, 7};
    cout << sol.secondLargest(nums2) << '\n';  // -1

    vector<int> nums3 = {5};                   // 只有一个元素
    cout << sol.secondLargest(nums3) << '\n';  // -1

    vector<int> nums4 = {-10, -5, -5, -3};     // 全负数
    cout << sol.secondLargest(nums4) << '\n';  // -5

    return 0;
}