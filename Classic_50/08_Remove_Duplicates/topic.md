Remove Duplicates

Given a list of integers nums, return a new list with all duplicates removed, preserving the original order of first appearances.

Examples
Example 1:

Input: nums = [1, 2, 3, 2, 1, 4]
Output: [1, 2, 3, 4]
Example 2:

Input: nums = [5, 5, 5, 5]
Output: [5]
Constraints
0 <= len(nums) <= 10^5
-10^9 <= nums[i] <= 10^9
Hints
Use a set to track seen elements.
Iterate and only add unseen elements to the result.