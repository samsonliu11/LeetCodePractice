# Time: O(n + g) for g guesses
# Space: O(n + g)
# Topic: Tree, Dynamic Programming, Hash Table
class Solution:
    def rootCount(self, edges: list[list[int]], guesses: list[list[int]], k: int) -> int:
        n = len(edges) + 1
        graph = [[] for _ in range(n)]
        for a, b in edges:
            graph[a].append(b)
            graph[b].append(a)
        guessed = {u * n + v for u, v in guesses}
        # shift[v]: change in correct guesses when the root moves from node 0 to v.
        shift, order = [None] * n, [0]
        shift[0] = correct = 0
        for u in order:
            for v in graph[u]:
                if shift[v] is None:
                    down = u * n + v in guessed
                    correct += down
                    # Only the direction of this edge differs between roots u and v.
                    shift[v] = shift[u] - down + (v * n + u in guessed)
                    order.append(v)
        return sum(correct + change >= k for change in shift)
