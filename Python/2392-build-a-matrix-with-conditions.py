# Time: O(k^2 + n + m)
# Space: O(k + n + m) excluding the output
# Topic: Topological Sort, Matrix, Graph
class Solution:
    def buildMatrix(
        self, k: int, rowConditions: list[list[int]], colConditions: list[list[int]]
    ) -> list[list[int]]:
        def arrange(conditions):
            after, pending = [[] for _ in range(k + 1)], [0] * (k + 1)
            for first, second in conditions:
                after[first].append(second)
                pending[second] += 1
            order = [v for v in range(1, k + 1) if not pending[v]]
            for v in order:
                for w in after[v]:
                    pending[w] -= 1
                    if not pending[w]:
                        order.append(w)
            return order

        rows, cols = arrange(rowConditions), arrange(colConditions)
        # A shorter order means a cycle kept some numbers waiting forever.
        if len(rows) < k or len(cols) < k:
            return []
        column = {value: c for c, value in enumerate(cols)}
        matrix = [[0] * k for _ in range(k)]
        for r, value in enumerate(rows):
            matrix[r][column[value]] = value
        return matrix
