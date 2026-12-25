# Time: O(n^3)
# Space: O(n)
# Topic: Dynamic Programming, Greedy, String
class Solution:
    def minOperations(self, word1: str, word2: str) -> int:
        n = len(word1)

        def repairs(pairs):
            # One swap settles (a, b) together with (b, a); any other mismatch is a replacement.
            waiting, cost = {}, 0
            for a, b in pairs:
                if a == b:
                    continue
                if waiting.get((b, a), 0):
                    waiting[b, a] -= 1
                else:
                    waiting[a, b] = waiting.get((a, b), 0) + 1
                    cost += 1
            return cost

        best = [0] + [n] * n
        for end in range(1, n + 1):
            for start in range(end):
                source, target = word1[start:end], word2[start:end]
                cost = min(repairs(zip(source, target)), 1 + repairs(zip(reversed(source), target)))
                best[end] = min(best[end], best[start] + cost)
        return best[n]
