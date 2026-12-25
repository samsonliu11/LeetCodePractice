# Time: O(n + sqrt(k))
# Space: O(n)
# Topic: Prefix Sum, Hash Table, Number Theory
class Solution:
    def beautifulSubstrings(self, s: str, k: int) -> int:
        # v * v is divisible by k exactly when v is a multiple of the smallest such root.
        root = 1
        while root * root % k:
            root += 1
        seen, balance, total = {(0, 0): 1}, 0, 0
        for i, c in enumerate(s, 1):
            balance += 1 if c in "aeiou" else -1
            key = balance, i % (2 * root)
            earlier = seen.get(key, 0)
            total += earlier
            seen[key] = earlier + 1
        return total
