# Time: O(m log m + n log n)
# Space: O(m + n)
# Topic: Greedy, Sorting
class Solution:
    def minimumCost(self, m: int, n: int, horizontalCut: list[int], verticalCut: list[int]) -> int:
        cuts = [(cost, 0) for cost in horizontalCut] + [(cost, 1) for cost in verticalCut]
        # pieces[d]: how many pieces a cut in direction d has to cross.
        pieces, total = [1, 1], 0
        for cost, direction in sorted(cuts, reverse=True):
            total += cost * pieces[direction]
            pieces[1 - direction] += 1
        return total
