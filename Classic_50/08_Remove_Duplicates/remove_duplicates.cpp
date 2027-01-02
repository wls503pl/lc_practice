#include <vector>
#include <unordered_set>
#include <iostream>

std::vector<int> removeDuplicates(const std::vector<int>& nums) {
    std::vector<int> result;
    result.reserve(nums.size());

    std::unordered_set<int> seen;
    seen.reserve(nums.size() * 2);      // reduce rehashing

    for (auto n : nums) {
        // insert 返回 { iterator, bool }, bool 为 true 表示之前没有这个元素
        if (seen.insert(n).second) {
            result.emplace_back(n);
        }
    }

    return result;
}

int main() {
    auto a = removeDuplicates({1, 2, 3, 2, 1, 4});
    auto b = removeDuplicates({5, 5, 5, 5});

    for (int x : a) std::cout << x << ' '; std::cout << '\n';
    for (int x : b) std::cout << x << ' '; std::cout << '\n';
}
