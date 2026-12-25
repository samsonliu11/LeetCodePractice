# Time: O(s log n + v log v) for s the number of (element, divisor) pairs and values up to v
# Space: O(s + v)
# Topic: Fenwick Tree, Number Theory, Dynamic Programming
from collections import defaultdict


class Solution:
    def totalBeauty(self, nums: list[int]) -> int:
        mod = 1_000_000_007
        top = max(nums)
        places = defaultdict(list)
        for i, x in enumerate(nums):
            places[x].append(i)
        phi = list(range(top + 1))
        for p in range(2, top + 1):
            if phi[p] == p:
                for multiple in range(p, top + 1, p):
                    phi[multiple] -= phi[multiple] // p
        # g equals the sum of phi over its divisors, so every d counts all subsequences of its multiples.
        total = 0
        for d in range(1, top + 1):
            values = [x for x in range(d, top + 1, d) if x in places]
            if values:
                total += phi[d] * self.increasing([places[x] for x in values], mod)
        return total % mod

    def increasing(self, groups, mod):
        # Number of strictly increasing subsequences; groups lists the indices of each value.
        if len(groups) == 1:
            return len(groups[0])
        order = sorted((i, rank) for rank, group in enumerate(groups, 1) for i in group)
        size = len(groups)
        tree = [0] * (size + 1)
        total = 0
        for _, rank in order:
            ways, i = 1, rank - 1
            while i:
                ways += tree[i]
                i &= i - 1
            total += ways
            ways %= mod
            while rank <= size:
                tree[rank] += ways
                rank += rank & -rank
        return total
