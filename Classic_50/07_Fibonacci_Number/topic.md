Fibonacci Number

The Fibonacci numbers form a sequence where each number is the sum of the two preceding ones: F(0) = 0, F(1) = 1, F(n) = F(n-1) + F(n-2).

Given n, calculate F(n).

Examples
Example 1:

Input: n = 4
Output: 3
Explanation: F(4) = F(3) + F(2) = 2 + 1 = 3
Example 2:

Input: n = 10
Output: 55
Constraints
0 <= n <= 30
Hints
A naive recursive solution has exponential time. Can you use iteration or memoization?
Iterative approach uses O(1) space.