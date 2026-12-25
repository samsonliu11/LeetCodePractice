# Time: O(n)
# Space: O(n)
# Topic: String, KMP
class Solution:
    def longestPrefix(self, s: str) -> str:
        # border[i]: length of the longest proper prefix of s[:i + 1] that is also its suffix.
        border = [0] * len(s)
        size = 0
        for i in range(1, len(s)):
            while size and s[i] != s[size]:
                size = border[size - 1]
            if s[i] == s[size]:
                size += 1
            border[i] = size
        return s[:size]
