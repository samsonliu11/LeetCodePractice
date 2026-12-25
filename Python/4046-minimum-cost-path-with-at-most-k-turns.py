# Time: O(k * m * n)
# Space: O(m * n)
# Topic: Dynamic Programming, Matrix, Shortest Path
class Solution:
    def minCost(self, grid: list[list[int]], k: int) -> int:
        far = float("inf")

        def sweep(costs, starts):
            """Extend every start along its line in both directions."""
            result = []
            for line, entry in zip(costs, starts):
                best, run = [], far
                for cost, begin in zip(line, entry):
                    run = min(run + cost, begin)
                    best.append(run)
                run = far
                for i in range(len(line) - 1, -1, -1):
                    run = min(run + line[i], entry[i])
                    if run < best[i]:
                        best[i] = run
                result.append(best)
            return result

        m, n = len(grid), len(grid[0])
        flipped = list(zip(*grid))
        start = [[far] * n for _ in range(m)]
        start[0][0] = grid[0][0]
        across = sweep(grid, start)
        # down is stored transposed so that vertical runs are rows as well.
        down = sweep(flipped, list(zip(*start)))
        for _ in range(k):
            across, down = sweep(grid, list(zip(*down))), sweep(flipped, list(zip(*across)))
        best = min(across[-1][-1], down[-1][-1])
        return best if best < far else -1
