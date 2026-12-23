Given an integer n, return a list of strings where for each number from 1 to n:

If the number is divisible by 3, the string is "Fizz"
If the number is divisible by 5, the string is "Buzz"
If the number is divisible by both 3 and 5, the string is "FizzBuzz"
Otherwise, the string is the number itself
Examples
Example 1:

Input: n = 5
Output: ["1", "2", "Fizz", "4", "Buzz"]
Example 2:

Input: n = 15
Output: ["1", "2", "Fizz", "4", "Buzz", "Fizz", "7", "8", "Fizz", "Buzz", "11", "Fizz", "13", "14", "FizzBuzz"]
Constraints
1 <= n <= 10^4
Hints
Check divisibility by 15 first (or by both 3 and 5) before checking individually.