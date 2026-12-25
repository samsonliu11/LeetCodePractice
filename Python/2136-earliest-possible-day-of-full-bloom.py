# Time: O(n log n)
# Space: O(n)
# Topic: Greedy, Sorting
class Solution:
    def earliestFullBloom(self, plantTime: list[int], growTime: list[int]) -> int:
        planted = bloom = 0
        # Growth runs in parallel, so the slowest growers go into the ground first.
        for grow, plant in sorted(zip(growTime, plantTime), reverse=True):
            planted += plant
            bloom = max(bloom, planted + grow)
        return bloom
