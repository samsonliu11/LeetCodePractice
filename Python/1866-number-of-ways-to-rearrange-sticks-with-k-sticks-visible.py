# Time: O(n * k)
# Space: O(k)
# Topic: Dynamic Programming, Combinatorics, Counting
class Solution:
    def rearrangeSticks(self, n: int, k: int) -> int:
        mod = 1_000_000_007
        # ways[v]: orders of the sticks so far with v visible ones.
        ways = [1] + [0] * k
        for placed in range(n):
            # A new shortest stick shows only at the front; behind any other it stays hidden.
            ways = [(placed * hidden + shown) % mod for hidden, shown in zip(ways, [0] + ways)]
        return ways[k]
