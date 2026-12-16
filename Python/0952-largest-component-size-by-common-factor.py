# Time: O(M log log M + n log M)
# Space: O(M)
# Topic: Union Find, Number Theory


class Solution:
    def largestComponentSize(self, nums: list[int]) -> int:
        limit = max(nums) + 1
        spf = list(range(limit))
        for p in range(2, int(limit ** 0.5) + 1):
            if spf[p] == p:
                for q in range(p * p, limit, p):
                    if spf[q] == q:
                        spf[q] = p

        parent = list(range(limit))

        def find(x: int) -> int:
            while parent[x] != x:
                parent[x] = parent[parent[x]]
                x = parent[x]
            return x

        # Each number is merged into the sets of its prime factors, which act as hubs.
        anchor = []
        for x in nums:
            v = x
            first = None
            while v > 1:
                p = spf[v]
                while v % p == 0:
                    v //= p
                if first is None:
                    first = p
                else:
                    a, b = find(first), find(p)
                    if a != b:
                        parent[b] = a
            anchor.append(first)

        sizes = {}
        best = 1
        for p in anchor:
            if p is not None:
                root = find(p)
                sizes[root] = sizes.get(root, 0) + 1
                best = max(best, sizes[root])
        return best
