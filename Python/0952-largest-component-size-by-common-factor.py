# Time: O(M log log M + n log M) for maximum value M
# Space: O(M)
# Topic: Graph, Union-Find, Math
class Solution:
    def largestComponentSize(self, nums: list[int]) -> int:
        limit = max(nums)
        # smallest[v] is the least prime factor of v.
        smallest = list(range(limit + 1))
        for p in range(2, int(limit ** 0.5) + 1):
            if smallest[p] == p:
                for multiple in range(p * p, limit + 1, p):
                    if smallest[multiple] == multiple:
                        smallest[multiple] = p

        # Primes are the union-find nodes; every number links its own prime factors.
        root = list(range(limit + 1))

        def find(node: int) -> int:
            while root[node] != node:
                root[node] = root[root[node]]
                node = root[node]
            return node

        for num in nums:
            anchor = find(smallest[num])
            rest = num
            while rest > 1:
                p = smallest[rest]
                while rest % p == 0:
                    rest //= p
                root[find(p)] = anchor
        sizes = {}
        for num in nums:
            group = find(smallest[num])
            sizes[group] = sizes.get(group, 0) + 1
        return max(sizes.values())
