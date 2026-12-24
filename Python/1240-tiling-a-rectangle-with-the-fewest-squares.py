# Time: O(m^S) worst case for S squares in the answer, pruned by the incumbent
# Space: O(m + S)
# Topic: Backtracking, Branch and Bound
class Solution:
    def tilingRectangle(self, n: int, m: int) -> int:
        if n < m:
            n, m = m, n
        # Fill bottom-up: heights[c] is the filled height of column c.
        heights = [0] * m
        best = n * m
        largest = m * m

        def place(used: int, empty: int) -> None:
            nonlocal best
            if empty == 0:
                best = used
                return
            # Even the largest squares would need this many more pieces.
            if used - (-empty // largest) >= best:
                return
            low = min(heights)
            left = heights.index(low)
            right = left
            while right < m and heights[right] == low:
                right += 1
            # The lowest, leftmost corner must hold the corner of some square.
            for size in range(min(right - left, n - low), 0, -1):
                heights[left:left + size] = [low + size] * size
                place(used + 1, empty - size * size)
                heights[left:left + size] = [low] * size

        place(0, n * m)
        return best
