# Time: O(m * n * 2^n) for m rows and n columns
# Space: O(2^n)
# Topic: Dynamic Programming, Bitmask
class Solution:
    def connectTwoGroups(self, cost: list[list[int]]) -> int:
        size = len(cost[0])
        # best[mask]: cheapest links of the rows so far that cover exactly the columns in mask.
        best = [float("inf")] * (1 << size)
        best[0] = 0
        for row in cost:
            following = [float("inf")] * (1 << size)
            for mask in range(1 << size):
                for j, price in enumerate(row):
                    bit = 1 << j
                    if mask & bit:
                        # The row's first link comes from best, further ones from following.
                        total = price + min(best[mask], best[mask ^ bit], following[mask ^ bit])
                        if total < following[mask]:
                            following[mask] = total
            best = following
        return best[-1]
