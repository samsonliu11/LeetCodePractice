# Time: O(n^2 * k)
# Space: O(n^2)
# Topic: Dynamic Programming, Sorting
class Solution:
    def minDistance(self, houses: list[int], k: int) -> int:
        houses = sorted(houses)
        n = len(houses)
        # near[i][j]: one mailbox for houses i..j; at a median, the outer pair costs its gap.
        near = [[0] * n for _ in range(n)]
        for i in range(n - 2, -1, -1):
            for j in range(i + 1, n):
                near[i][j] = near[i + 1][j - 1] + houses[j] - houses[i]

        best = near[0]
        for boxes in range(1, k):
            best = [0 if j < boxes else min(best[i - 1] + near[i][j] for i in range(boxes, j + 1))
                    for j in range(n)]
        return best[-1]
