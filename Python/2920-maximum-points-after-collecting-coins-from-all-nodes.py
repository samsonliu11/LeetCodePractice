# Time: O(n log c) for coin counts up to c
# Space: O(n)
# Topic: Tree, Dynamic Programming, Bit Manipulation
class Solution:
    def maximumPoints(self, edges: list[list[int]], coins: list[int], k: int) -> int:
        n = len(coins)
        graph = [[] for _ in range(n)]
        for a, b in edges:
            graph[a].append(b)
            graph[b].append(a)
        # Slot n collects the result of the root.
        parent, order = [n] * n, [0]
        for u in order:
            for v in graph[u]:
                if v != parent[u]:
                    parent[v] = u
                    order.append(v)
        order.reverse()
        # below[v]: best total of the children of v when their piles were halved once more.
        # Once every pile is empty, halving again scores zero everywhere.
        below = [0] * (n + 1)
        for halved in range(max(1, max(coins).bit_length()) - 1, -1, -1):
            current = [0] * (n + 1)
            for v in order:
                pile = coins[v] >> halved
                full = pile - k + current[v]
                half = (pile >> 1) + below[v]
                current[parent[v]] += full if full > half else half
            below = current
        return below[n]
