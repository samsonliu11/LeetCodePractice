# Time: O(n^2)
# Space: O(n)
# Topic: Dynamic Programming
class Solution:
    def maxSizeSlices(self, slices: list[int]) -> int:
        picks = len(slices) // 3

        def best(row: list[int]) -> int:
            """Largest sum of `picks` pairwise non-adjacent entries of a line."""
            # Entry t holds the optimum for t picks, up to one and two positions earlier.
            before = [0] + [float("-inf")] * picks
            current = before[:]
            for size in row:
                taken = [0] + [max(keep, base + size) for keep, base in zip(current[1:], before)]
                before, current = current, taken
            return current[picks]

        # The first and last slice touch, so at most one of them is taken.
        return max(best(slices[1:]), best(slices[:-1]))
