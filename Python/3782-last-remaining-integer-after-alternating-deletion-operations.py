# Time: O(log n)
# Space: O(1)
# Topic: Math, Simulation
class Solution:
    def lastInteger(self, n: int) -> int:
        first, step, from_left = 1, 1, True
        while n > 1:
            # Passing from the right drops the first number when the count is even.
            if not from_left and n % 2 == 0:
                first += step
            n = (n + 1) // 2
            step *= 2
            from_left = not from_left
        return first
