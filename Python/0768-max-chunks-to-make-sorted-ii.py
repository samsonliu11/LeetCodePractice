# Time: O(n)
# Space: O(n)
# Topic: Greedy, Prefix Maximum
class Solution:
    def maxChunksToSorted(self, arr: list[int]) -> int:
        # floor[i]: smallest value from position i on.
        floor = [float("inf")] * (len(arr) + 1)
        for i in range(len(arr) - 1, -1, -1):
            floor[i] = min(arr[i], floor[i + 1])
        chunks, highest = 0, 0
        for i, value in enumerate(arr):
            highest = max(highest, value)
            # A cut is legal exactly when nothing to its right is smaller than anything to its left.
            chunks += highest <= floor[i + 1]
        return chunks
