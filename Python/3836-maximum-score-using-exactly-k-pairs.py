# Time: O(n * m * k)
# Space: O(n * m)
# Topic: Dynamic Programming, Arrays
class Solution:
    def maxScore(self, nums1: list[int], nums2: list[int], k: int) -> int:
        n, m = len(nums1), len(nums2)
        lowest = float("-inf")
        # best[i][j]: score of the pairs so far within the first i and j numbers.
        best = [[0] * (m + 1) for _ in range(n + 1)]
        for _ in range(k):
            following = [[lowest] * (m + 1)]
            for x, before in zip(nums1, best):
                row, last = [lowest], lowest
                for y, diagonal, above in zip(nums2, before, following[-1][1:]):
                    paired = diagonal + x * y
                    if above > last:
                        last = above
                    if paired > last:
                        last = paired
                    row.append(last)
                following.append(row)
            best = following
        return best[n][m]
