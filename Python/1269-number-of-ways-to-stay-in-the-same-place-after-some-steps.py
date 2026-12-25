# Time: O(s * min(s, a)) for s steps and array length a
# Space: O(min(s, a))
# Topic: Dynamic Programming, Counting
class Solution:
    def numWays(self, steps: int, arrLen: int) -> int:
        mod = 1_000_000_007
        # Going past the halfway number of steps leaves no time to return.
        width = min(arrLen, steps // 2 + 1)
        ways = [1] + [0] * (width - 1)
        for _ in range(steps):
            ways = [(a + b + c) % mod for a, b, c in zip([0] + ways, ways, ways[1:] + [0])]
        return ways[0]
