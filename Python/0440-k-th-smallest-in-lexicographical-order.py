# Time: O(log^2 n)
# Space: O(1)
# Topic: Trie, Math
class Solution:
    def findKthNumber(self, n: int, k: int) -> int:
        prefix = 1
        k -= 1
        while k:
            # Count the numbers in [1, n] that start with the current prefix.
            size, low, high = 0, prefix, prefix + 1
            while low <= n:
                size += min(high, n + 1) - low
                low, high = 10 * low, 10 * high
            if size <= k:
                k -= size
                prefix += 1
            else:
                k -= 1
                prefix *= 10
        return prefix
