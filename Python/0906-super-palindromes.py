# Time: O(r^(1 / 4) * log r) for right bound r
# Space: O(1)
# Topic: Math, Enumeration, String
from itertools import count


class Solution:
    def superpalindromesInRange(self, left: str, right: str) -> int:
        low, high = int(left), int(right)
        total = 0
        # Roots stay below 10^9, so building them from their first half needs under 10^5 seeds.
        for skip_middle in (0, 1):
            for seed in count(1):
                half = str(seed)
                square = int(half + half[::-1][skip_middle:]) ** 2
                if square > high:
                    break
                if square >= low and str(square) == str(square)[::-1]:
                    total += 1
        return total
