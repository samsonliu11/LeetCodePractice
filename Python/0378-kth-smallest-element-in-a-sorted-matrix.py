# Time: O(n log R) for value range R
# Space: O(1)
# Topic: Binary Search, Matrix
class Solution:
    def kthSmallest(self, matrix: list[list[int]], k: int) -> int:
        n = len(matrix)
        low, high = matrix[0][0], matrix[-1][-1]
        while low < high:
            middle = (low + high) // 2
            # The per-row count of values <= middle only shrinks going down.
            count = 0
            width = n
            for row in matrix:
                while width and row[width - 1] > middle:
                    width -= 1
                count += width
            if count >= k:
                high = middle
            else:
                low = middle + 1
        return low
