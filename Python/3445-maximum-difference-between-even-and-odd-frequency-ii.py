# Time: O(c^2 * n) for c = 5 characters
# Space: O(n)
# Topic: Sliding Window, Prefix Sum, Enumeration
from itertools import accumulate, permutations


class Solution:
    def maxDifference(self, s: str, k: int) -> int:
        counts = {c: [0, *accumulate(int(x == c) for x in s)] for c in set(s)}
        best = float("-inf")
        for a, b in permutations(counts.values(), 2):
            # least[parity of a][parity of b]: smallest a - b over usable starts.
            least = [[float("inf")] * 2 for _ in range(2)]
            start = 0
            for end in range(k, len(s) + 1):
                x, y = a[end], b[end]
                # A usable start leaves k characters and at least one b.
                while start <= end - k and b[start] < y:
                    p, q = a[start], b[start]
                    if p - q < least[p % 2][q % 2]:
                        least[p % 2][q % 2] = p - q
                    start += 1
                gain = x - y - least[1 - x % 2][y % 2]
                if gain > best:
                    best = gain
        return best
