# Time: O(n)
# Space: O(n)
# Topic: Tree, Dynamic Programming, Depth-First Search, Bit Manipulation
class Solution:
    def minActivationCost(self, edges: list[list[int]], values: list[int]) -> int:
        n = len(values)
        near = [[] for _ in range(n)]
        for u, v, cost in edges:
            near[u].append((v, cost))
            near[v].append((u, cost))
        order, parent, price = [0], [-1] * n, [0] * n
        for u in order:
            for v, cost in near[u]:
                if v != parent[u]:
                    parent[v], price[v] = u, cost
                    order.append(v)
        far = float("inf")
        # The parity of set bits adds up under XOR. down[u][q]: cheapest path from u downwards with parity q.
        own = [value.bit_count() % 2 for value in values]
        down = [[far, far] for _ in range(n)]
        for u, parity in enumerate(own):
            down[u][parity] = 0
        best = far
        for v in reversed(order[1:]):
            u = parent[v]
            (even, odd), into = [cost + price[v] for cost in down[v]], down[u]
            best = min(best, into[0] + even, into[1] + odd)
            flip = own[u]
            into[flip] = min(into[flip], even)
            into[1 - flip] = min(into[1 - flip], odd)
        return best if best < far else -1
