# Time: O(m * n log(m * n))
# Space: O(m * n)
# Topic: Greedy, Sorting, Matrix
class Solution:
    def maxSpending(self, values: list[list[int]]) -> int:
        # The cheapest remaining item is always available, so buy everything in ascending order.
        items = sorted(value for shop in values for value in shop)
        return sum(day * value for day, value in enumerate(items, 1))
