# Time: O(m * n * log(m * n))
# Space: O(m * n)
# Topic: Dynamic Programming, Sorting, Matrix
class Solution:
    def longestIncreasingPath(self, matrix: list[list[int]]) -> int:
        # The -1 border is below every legal value and always keeps path length 0.
        width = len(matrix[0]) + 1
        cells = [-1] * width + [value for row in matrix for value in (*row, -1)] + [-1] * width
        longest = [0] * len(cells)
        # Ascending values form a topological order of the "steps up to" relation.
        for cell in sorted(range(len(cells)), key=cells.__getitem__):
            value = cells[cell]
            if value < 0:
                continue
            best = 0
            for other in (cell - 1, cell + 1, cell - width, cell + width):
                if cells[other] < value and longest[other] > best:
                    best = longest[other]
            longest[cell] = best + 1
        return max(longest)
