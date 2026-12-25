# Time: O(n log v) for values up to v
# Space: O(1)
# Topic: Binary Search, Math, Greedy
class Solution:
    def maxTotalValue(self, value: list[int], decay: list[int], m: int) -> int:

        def picks(threshold):
            # Selections whose gain is at least the threshold.
            return sum((v - threshold) // d + 1 for v, d in zip(value, decay) if v >= threshold)

        # Largest threshold that m gains reach, or 0 if there are fewer positive gains.
        low, high = 0, max(value)
        while low < high:
            middle = (low + high + 1) // 2
            if picks(middle) >= m:
                low = middle
            else:
                high = middle - 1
        total = 0
        for v, d in zip(value, decay):
            # All gains above the threshold are taken.
            if v > low:
                count = (v - low - 1) // d + 1
                total += count * v - d * (count * (count - 1) // 2)
                m -= count
        return (total + m * low) % 1_000_000_007
