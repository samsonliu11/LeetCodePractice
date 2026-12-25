# Time: O(q log v) for bounds up to v
# Space: O(1)
# Topic: Math, Greedy, Prefix Sum
class Solution:
    def minOperations(self, queries: list[list[int]]) -> int:

        def steps(n):
            # Base-4 digits of all numbers up to n: each power of 4 counts for the numbers from it on.
            total, power = 0, 1
            while power <= n:
                total += n - power + 1
                power *= 4
            return total

        # Two numbers can be served at a time, and no single one needs more than half of the total.
        return sum((steps(r) - steps(l - 1) + 1) // 2 for l, r in queries)
