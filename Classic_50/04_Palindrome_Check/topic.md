Given a string s, determine if it is a palindrome, considering only alphanumeric characters and ignoring case.

Examples
Example 1:

Input: s = "A man, a plan, a canal: Panama"
Output: True
Explanation: "amanaplanacanalpanama" is a palindrome.
Example 2:

Input: s = "race a car"
Output: False
Example 3:

Input: s = " "
Output: True
Explanation: After removing non-alphanumeric characters, s is empty, which is a palindrome.
Constraints
1 <= len(s) <= 2 * 10^5
s consists of printable ASCII characters.
Hints
First filter out non-alphanumeric characters, then compare.
A two-pointer approach can check in O(n) with O(1) space.