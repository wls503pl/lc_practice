#include <cstdint>
#include <iostream>
#include <unordered_map>
#include <vector>

class Solution {
public:
    [[nodiscard]] std::vector<int> twoSum(const std::vector<int>& nums, int target) {
        // 使用 int64_t 防止计算补数时发生整数溢出
        std::unordered_map<std::int64_t, std::size_t> seen;
        seen.reserve(nums.size());      // 预分配足够空间，减少 rehash 开销

        for (std::size_t i = 0; i < nums.size(); ++i) {
            const std::int64_t complement = static_cast<std::int64_t>(target) - nums[i];
            if (auto it = seen.find(complement); it != seen.end()) {
                return { static_cast<int>(it->second), static_cast<int>(i) };
            }

            seen.emplace(nums[i], i);
        }

        return {};
    }
};

// 测试代码
int main() {
    Solution solution;

    std::vector<int> nums1 = {2, 7, 11, 15};
    auto res1 = solution.twoSum(nums1, 9);
    std::cout << "Example 1: [" << res1[0] << ", " << res1[1] << "]\n";

    std::vector<int> nums2 = {3, 2, 4};
    auto res2 = solution.twoSum(nums2, 6);
    std::cout << "Example 2: [" << res2[0] << ", " << res2[1] << "]\n";

    return 0;
}