# Time: O(n log n)
# Space: O(n)
# Topic: Tree, Union-Find, Number Theory
from typing import List


class Solution:
    def countPaths(self, n: int, edges: List[List[int]]) -> int:
        prime = [False, False] + [True] * (n - 1)
        for p in range(2, int(n**0.5) + 1):
            if prime[p]:
                prime[p * p::p] = [False] * len(range(p * p, n + 1, p))

        # Join the labels that are not prime into components.
        root, size = list(range(n + 1)), [1] * (n + 1)

        def find(x: int) -> int:
            while root[x] != x:
                root[x] = x = root[root[x]]
            return x

        for a, b in edges:
            if not prime[a] and not prime[b]:
                a, b = find(a), find(b)
                if size[a] < size[b]:
                    a, b = b, a
                root[b] = a
                size[a] += size[b]

        # Count each path at its prime: ends lie in two different components, or one is the prime.
        paths, reached = 0, [1] * (n + 1)
        for a, b in edges:
            if prime[a] != prime[b]:
                middle, other = (a, b) if prime[a] else (b, a)
                nodes = size[find(other)]
                paths += reached[middle] * nodes
                reached[middle] += nodes
        return paths
