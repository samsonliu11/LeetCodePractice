# Time: O(n + e)
# Space: O(n + e)
# Topic: Graph, Greedy, Enumeration
class Solution:
    def maximumScore(self, scores: list[int], edges: list[list[int]]) -> int:
        # The outer node next to b must avoid only a and d, so three candidates always suffice.
        top = [[] for _ in scores]
        for u, v in edges:
            for node, neighbor in ((u, v), (v, u)):
                best = top[node]
                best.append((scores[neighbor], neighbor))
                if len(best) > 3:
                    best.remove(min(best))

        answer = -1
        for b, c in edges:
            middle = scores[b] + scores[c]
            for left, a in top[b]:
                if a == c:
                    continue
                for right, d in top[c]:
                    if d != a and d != b:
                        answer = max(answer, middle + left + right)
        return answer
