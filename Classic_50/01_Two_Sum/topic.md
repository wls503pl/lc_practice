Given an array of integers nums and an integer target, return the indices of the two numbers such that they add up to target.

You may assume that each input would have exactly one solution, and you may not use the same element twice. Return the answer in any order.

Examples
Example 1:

Input: nums = [2, 7, 11, 15], target = 9
Output: [0, 1]
Explanation: nums[0] + nums[1] == 9
Example 2:

Input: nums = [3, 2, 4], target = 6
Output: [1, 2]
Constraints
2 <= len(nums) <= 10^4
-10^9 <= nums[i] <= 10^9
Only one valid answer exists.
Hints
A brute force approach checks every pair — O(n²). Can you do better?
Think about using a hash map to look up complements in O(1).