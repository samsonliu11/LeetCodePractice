# Time: O(n^2)
# Space: O(n^2)
# Topic: Hash Table, Counting, Greedy
from collections import Counter


class Solution:
    def maximumWidth(self, planks: list[int]) -> int:
        count = Counter(planks)
        width = Counter(count)
        heights = list(count)
        for i, a in enumerate(heights):
            # Two planks of the same height, then every other partner once.
            width[2 * a] += count[a] // 2
            for b in heights[:i]:
                width[a + b] += min(count[a], count[b])
        return max(width.values())
