# Time: O(m * n)
# Space: O(n)
# Topic: Dynamic Programming, String
class Solution:
    def numDistinct(self, s: str, t: str) -> int:
        # Positions of each letter in t, last first, so updates never feed one another.
        positions = {}
        for j in range(len(t) - 1, -1, -1):
            positions.setdefault(t[j], []).append(j)
        # ways[j] counts how often t[:j] occurs in the scanned part of s.
        ways = [1] + [0] * len(t)
        for letter in s:
            for j in positions.get(letter, ()):
                ways[j + 1] += ways[j]
        return ways[-1]
