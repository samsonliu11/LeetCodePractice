# Time: O(r * c^2) for r rows and c columns
# Space: O(c^2)
# Topic: Dynamic Programming, Matrix
class Solution:
    def cherryPickup(self, grid: list[list[int]]) -> int:
        cols = len(grid[0])
        blocked = [-1] * (cols + 2)
        # best[a + 1][b + 1]: most cherries from the rows below with robots in columns a and b.
        best = [[0] * (cols + 2) for _ in range(cols + 2)]
        for row in reversed(grid):
            # Each robot moves by at most one column, so the best successor is the maximum of a
            # 3 x 3 block, taken along one axis and then along the other.
            across = [list(map(max, line, line[1:], line[2:])) for line in best]
            following = [blocked]
            for a, options in enumerate(zip(across, across[1:], across[2:])):
                here = row[a]
                line = [here + cherries + more for cherries, more in zip(row, map(max, *options))]
                line[a] -= here
                following.append([-1, *line, -1])
            following.append(blocked)
            best = following
        return best[1][cols]
