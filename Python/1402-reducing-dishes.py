# Time: O(n log n)
# Space: O(n)
# Topic: Greedy, Sorting, Prefix Sum
class Solution:
    def maxSatisfaction(self, satisfaction: list[int]) -> int:
        best = suffix = 0
        # Cooking one more, less satisfying dish first delays all chosen dishes by one unit.
        for level in sorted(satisfaction, reverse=True):
            suffix += level
            if suffix <= 0:
                break
            best += suffix
        return best
