# Time: O(n log n * alpha(n) + q) for q queries
# Space: O(n)
# Topic: Graph, Union-Find, Math
class Solution:
    def areConnected(self, n: int, threshold: int, queries: list[list[int]]) -> list[bool]:
        root = list(range(n + 1))

        def find(node: int) -> int:
            while root[node] != node:
                root[node] = root[root[node]]
                node = root[node]
            return node

        for divisor in range(threshold + 1, n // 2 + 1):
            # A divisor already linked below it has had all its multiples joined before.
            if root[divisor] != divisor:
                continue
            for multiple in range(2 * divisor, n + 1, divisor):
                a, b = find(divisor), find(multiple)
                if a != b:
                    root[max(a, b)] = min(a, b)
        groups = [find(city) for city in range(n + 1)]
        return [groups[a] == groups[b] for a, b in queries]
