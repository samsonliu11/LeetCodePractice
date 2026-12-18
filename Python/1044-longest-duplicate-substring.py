# Time: O(n log n)
# Space: O(n)
# Topic: Advanced String Algorithms

class Solution:
    def longestDupSubstring(self, s: str) -> str:
        n = len(s)
        mod = (1 << 61) - 1
        base = 131
        codes = [ord(c) for c in s]
        prefix = [0] * (n + 1)
        power = [1] * (n + 1)
        for i, c in enumerate(codes):
            prefix[i + 1] = (prefix[i] * base + c) % mod
            power[i + 1] = power[i] * base % mod

        def find(length):
            seen = {}
            p = power[length]
            for i in range(n - length + 1):
                h = (prefix[i + length] - prefix[i] * p) % mod
                j = seen.get(h)
                if j is None:
                    seen[h] = i
                elif s[j:j + length] == s[i:i + length]:
                    return i
            return -1

        # A duplicate of length L implies one of every shorter length, so binary search L.
        lo, hi, start = 1, n - 1, -1
        while lo <= hi:
            mid = (lo + hi) // 2
            pos = find(mid)
            if pos >= 0:
                start, best = pos, mid
                lo = mid + 1
            else:
                hi = mid - 1
        return "" if start < 0 else s[start:start + best]
