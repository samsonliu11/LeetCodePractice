# Time: O(n + v) for values below v
# Space: O(n)
# Topic: Bit Manipulation, Hash Table, Counting
from collections import Counter
from typing import List


class Solution:
    def countPairs(self, nums: List[int], low: int, high: int) -> int:
        def ordered_pairs_below(limit: int) -> int:
            """Count ordered pairs, including equal positions, whose XOR is below limit."""
            total = 0
            prefixes = Counter(nums)
            while limit:
                if limit & 1:
                    # XORs that match limit in all higher bits but have a 0 where it has a 1.
                    differ = limit - 1
                    total += sum(count * prefixes.get(prefix ^ differ, 0)
                                 for prefix, count in prefixes.items())
                shorter = Counter()
                for prefix, count in prefixes.items():
                    shorter[prefix >> 1] += count
                prefixes = shorter
                limit >>= 1
            return total

        # Equal positions have XOR 0 < low, so they cancel out in the difference.
        return (ordered_pairs_below(high + 1) - ordered_pairs_below(low)) // 2
