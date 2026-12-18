# Time: O(n + m)
# Space: O(n + m)
# Topic: Advanced String Algorithms

class Solution:
    def repeatedStringMatch(self, a: str, b: str) -> int:
        # Any match starts inside the first copy of a, so ceil(|b| / |a|) + 1 copies suffice.
        times = -(-len(b) // len(a))
        text = a * (times + 1)
        fail = [0] * len(b)
        k = 0
        for i in range(1, len(b)):
            while k and b[i] != b[k]:
                k = fail[k - 1]
            if b[i] == b[k]:
                k += 1
            fail[i] = k
        k = 0
        for i, c in enumerate(text):
            while k and c != b[k]:
                k = fail[k - 1]
            if c == b[k]:
                k += 1
            if k == len(b):
                end = i + 1
                return -(-end // len(a))
        return -1
