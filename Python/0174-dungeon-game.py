# Time: O(m * n)
# Space: O(n)
# Topic: Dynamic Programming, Matrix
class Solution:
    def calculateMinimumHP(self, dungeon: list[list[int]]) -> int:
        cols = len(dungeon[0])
        # needed[c] is the least health required on entering column c of the row below.
        needed = [float("inf")] * (cols + 1)
        needed[cols - 1] = 1
        for row in reversed(dungeon):
            needed[cols] = float("inf")
            for c in range(cols - 1, -1, -1):
                # Health never drops below one, no matter how generous the later rooms are.
                needed[c] = max(1, min(needed[c], needed[c + 1]) - row[c])
        return needed[0]
