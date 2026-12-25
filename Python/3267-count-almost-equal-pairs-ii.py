# Time: O(n * d^4) for d = 7 digits
# Space: O(n + d^4)
# Topic: Hash Table, Enumeration, Counting
from collections import Counter


class Solution:
    def countPairs(self, nums: list[int]) -> int:
        size = len(str(max(nums)))
        powers = [10**i for i in range(size)]

        def swapped(x):
            # Results of one swap that changes the number.
            digits = [x // p % 10 for p in powers]
            return {x + (b - a) * (p - q) for i, (a, p) in enumerate(zip(digits, powers))
                    for b, q in zip(digits[:i], powers) if a != b}

        count, total = Counter(nums), 0
        for x, copies in count.items():
            total += copies * (copies - 1) // 2
            near = swapped(x)
            for y in list(near):
                near |= swapped(y)
            # Each unordered pair of different numbers is seen from its smaller one.
            total += copies * sum(count[y] for y in near if y > x and y in count)
        return total
