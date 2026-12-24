# Time: O(n)
# Space: O(1)
# Topic: Greedy, Array
class Solution:
    def minNumberOperations(self, target: list[int]) -> int:
        # An operation starts at one index, and only rises force new starts there.
        operations = previous = 0
        for height in target:
            if height > previous:
                operations += height - previous
            previous = height
        return operations
