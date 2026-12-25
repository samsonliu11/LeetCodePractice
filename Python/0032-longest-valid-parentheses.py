# Time: O(n)
# Space: O(n)
# Topic: String, Stack
class Solution:
    def longestValidParentheses(self, s: str) -> int:
        # Positions of brackets without a partner so far, after a sentinel.
        unmatched = [-1]
        longest = 0
        for i, bracket in enumerate(s):
            if bracket == ')' and len(unmatched) > 1 and s[unmatched[-1]] == '(':
                unmatched.pop()
                # Everything after the nearest unmatched bracket is well-formed.
                longest = max(longest, i - unmatched[-1])
            else:
                unmatched.append(i)
        return longest
