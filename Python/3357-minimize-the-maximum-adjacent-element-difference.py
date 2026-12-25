# Time: O(n)
# Space: O(1)
# Topic: Greedy, Math, Binary Search
class Solution:
    def minDifference(self, nums: list[int]) -> int:
        # Known neighbors around each gap, and whether the gap has more than one cell.
        gaps, best = [], 0
        last, length = None, 0
        for x in nums:
            if x < 0:
                length += 1
                continue
            if length:
                left = x if last is None else last
                gaps.append((min(left, x), max(left, x), length > 1))
            elif last is not None:
                best = max(best, abs(x - last))
            last, length = x, 0
        if last is None:
            return 0
        if length:
            gaps.append((last, last, length > 1))
        low = min((a for a, _, _ in gaps), default=0)
        high = max((b for _, b, _ in gaps), default=0)
        for a, b, wide in gaps:
            # One value near low or near high covers both sides, or a wide gap uses both values.
            needed = min(b - low + 1, high - a + 1) // 2
            if wide:
                needed = min(needed, (high - low + 2) // 3)
            best = max(best, needed)
        return best
