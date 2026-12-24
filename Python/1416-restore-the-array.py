# Time: O(n * d) for d digits in k
# Space: O(d)
# Topic: Dynamic Programming, String
class Solution:
    def numberOfArrays(self, s: str, k: int) -> int:
        mod = 10**9 + 7
        width = len(str(k))
        # ways[j] counts splits of the suffix starting j + 1 places right of the current digit.
        ways = [1] + [0] * (width - 1)
        for i in range(len(s) - 1, -1, -1):
            if s[i] == "0":
                # No number may start with a zero.
                count = 0
            else:
                # Only a number as long as k can exceed it.
                full = i + width <= len(s) and int(s[i:i + width]) <= k
                count = sum(ways if full else ways[:-1]) % mod
            ways = [count] + ways[:-1]
        return ways[0]
