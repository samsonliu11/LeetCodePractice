# Time: O(n^2 * 2^n + n^2 * L^2)
# Space: O(n * 2^n)
# Topic: Dynamic Programming, Bitmask, String
class Solution:
    def shortestSuperstring(self, words: list[str]) -> str:
        n = len(words)
        overlap = [[self._overlap(a, b) for b in words] for a in words]
        # saved[mask][first]: most letters saved by chaining the words of mask, starting with first.
        saved = [[-1] * n for _ in range(1 << n)]
        for i in range(n):
            saved[1 << i][i] = 0
        for mask in range(1, 1 << n):
            row = saved[mask]
            members = [(row[j], j) for j in range(n) if mask >> j & 1]
            for i in range(n):
                if not mask >> i & 1:
                    gains = overlap[i]
                    saved[mask | 1 << i][i] = max(value + gains[j] for value, j in members)

        mask = (1 << n) - 1
        current = max(range(n), key=saved[mask].__getitem__)
        text = words[current]
        while mask != 1 << current:
            rest = mask ^ 1 << current
            # Any successor that attains the stored optimum rebuilds an optimal chain.
            following = next(j for j in range(n) if rest >> j & 1
                             and saved[rest][j] + overlap[current][j] == saved[mask][current])
            text += words[following][overlap[current][following]:]
            mask, current = rest, following
        return text

    def _overlap(self, a: str, b: str) -> int:
        return next(k for k in range(min(len(a), len(b)), -1, -1) if a.endswith(b[:k]))
