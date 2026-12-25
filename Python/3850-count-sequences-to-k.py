# Time: O(n * s) for s distinct reachable values, bounded by exponent triples
# Space: O(s)
# Topic: Dynamic Programming, Hash Table, Number Theory
from collections import Counter


class Solution:
    def countSequences(self, nums: list[int], k: int) -> int:

        def pack(x):
            # Exponents of 2, 3 and 5 in one integer, so products become sums.
            code = 0
            for p, unit in ((2, 1), (3, 1000), (5, 1000000)):
                while x % p == 0:
                    x //= p
                    code += unit
            return code if x == 1 else None

        goal = pack(k)
        if goal is None:
            return 0
        ways = Counter({0: 1})
        for step in map(pack, nums):
            following = Counter()
            for code, count in ways.items():
                for change in (-step, 0, step):
                    following[code + change] += count
            ways = following
        return ways[goal]
