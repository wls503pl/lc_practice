Given an array of integers nums, return the second largest distinct element. If it does not exist, return -1.

Examples
Example 1:

Input: nums = [3, 1, 4, 1, 5, 9]
Output: 5
Example 2:

Input: nums = [7, 7, 7]
Output: -1
Explanation: There is no second distinct largest element.
Constraints
1 <= len(nums) <= 10^5
-10^9 <= nums[i] <= 10^9
Hints
Track the two largest distinct values in a single pass.
Be careful about duplicate maximum values.