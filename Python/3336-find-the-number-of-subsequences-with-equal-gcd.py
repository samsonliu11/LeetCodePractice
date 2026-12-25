# Time: O(v^2) for values up to v
# Space: O(v)
# Topic: Number Theory, Mobius Function, Counting
from math import lcm


class Solution:
    def subsequencePairCount(self, nums: list[int]) -> int:
        top = max(nums)
        multiples = [0] + [sum(x % d == 0 for x in nums) for d in range(1, top + 1)]
        mobius = [0, 1] + [0] * (top - 1)
        for d in range(1, top + 1):
            for m in range(2 * d, top + 1, d):
                mobius[m] -= mobius[d]
        free = [d for d in range(1, top + 1) if mobius[d]]
        total = 0
        for i in free:
            for j in free:
                both = lcm(i, j)
                sign = mobius[i] * mobius[j]
                for g in range(1, top // max(i, j) + 1):
                    # Disjoint non-empty pairs over multiples of g * i and of g * j.
                    a, b = multiples[g * i], multiples[g * j]
                    shared = multiples[g * both] if g * both <= top else 0
                    total += sign * ((3**shared << (a + b - 2 * shared)) - (1 << a) - (1 << b) + 1)
        return total % 1_000_000_007
