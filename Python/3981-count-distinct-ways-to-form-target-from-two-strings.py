# Time: O(n * m * l) for target length l
# Space: O(n * m)
# Topic: Dynamic Programming, Prefix Sum, Counting
from itertools import accumulate


class Solution:
    def interleaveCharacters(self, word1: str, word2: str, target: str) -> int:
        mod = 1_000_000_007
        n, m = len(word1), len(word2)
        # ways[i][j]: spellings so far whose last used characters are the i-th and j-th; 0 means none.
        ways = [[0] * (m + 1) for _ in range(n + 1)]
        ways[0][0] = 1
        for c in target:
            following = [[0] * (m + 1) for _ in range(n + 1)]
            above = [0] * (m + 1)
            for i in range(n + 1):
                if i and word1[i - 1] == c:
                    following[i] = above[:]
                above = [(x + y) % mod for x, y in zip(above, ways[i])]
                sums = list(accumulate(ways[i]))
                row = following[i]
                for j in range(1, m + 1):
                    if word2[j - 1] == c:
                        row[j] = (row[j] + sums[j - 1]) % mod
            ways = following
        return sum(sum(row[1:]) for row in ways[1:]) % mod
