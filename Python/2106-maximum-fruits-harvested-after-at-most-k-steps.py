# Time: O(n)
# Space: O(1)
# Topic: Sliding Window, Two Pointers, Array
class Solution:
    def maxTotalFruits(self, fruits: list[list[int]], startPos: int, k: int) -> int:
        best = harvest = first = 0
        for right, amount in fruits:
            harvest += amount
            # Walk to the nearer end first and then across the whole window.
            while first < len(fruits):
                left = fruits[first][0]
                nearest = min(abs(startPos - left), abs(startPos - right))
                if left > right or nearest + right - left <= k:
                    break
                harvest -= fruits[first][1]
                first += 1
            best = max(best, harvest)
        return best
