# Time: O(m log m) for m batteries
# Space: O(m)
# Topic: Greedy, Sorting
class Solution:
    def maxRunTime(self, n: int, batteries: list[int]) -> int:
        batteries = sorted(batteries)
        total = sum(batteries)
        # A battery above the average can only serve one computer, so retire both together.
        while batteries[-1] * n > total:
            total -= batteries.pop()
            n -= 1
        return total // n
