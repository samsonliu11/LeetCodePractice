# Time: O(n + m)
# Space: O(n + m)
# Topic: String Matching, String
class Solution:
    def minStartingIndex(self, s: str, pattern: str) -> int:
        n, m = len(s), len(pattern)

        def matches(text):
            # Z-function: common prefix length of text with each of its suffixes.
            z, left, right = [0] * len(text), 0, 0
            for i in range(1, len(text)):
                length = min(right - i, z[i - left]) if i < right else 0
                while i + length < len(text) and text[length] == text[i + length]:
                    length += 1
                z[i] = length
                if i + length > right:
                    left, right = i, i + length
            return z

        ahead = matches(pattern + "#" + s)[m + 1:]
        # behind[e]: common suffix of the pattern and s[:n - e].
        behind = matches(pattern[::-1] + "#" + s[::-1])[m + 1:]
        for i in range(n - m + 1):
            if ahead[i] + behind[n - m - i] >= m - 1:
                return i
        return -1
