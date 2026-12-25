# Time: O(n * M(k)) for M(k) the cost of multiplying k-term polynomials
# Space: O(n * k)
# Topic: Tree, Dynamic Programming, Counting, Math
class Solution:
    def countValidSubsets(self, parent: list[int], nums: list[int], k: int) -> int:
        mod, width = 1_000_000_007, 9

        def pack(counts):
            return int.from_bytes(b"".join(c.to_bytes(width, "little") for c in counts), "little")

        def multiply(a, b):
            # One product of packed integers convolves the counts; slots never overflow.
            raw = (pack(a) * pack(b)).to_bytes(2 * width * k, "little")
            sums = [int.from_bytes(raw[i:i + width], "little") for i in range(0, len(raw), width)]
            return [(low + high) % mod for low, high in zip(sums[:k], sums[k:])]

        n = len(parent)
        # Residue counts of the subtree sums with the node skipped or taken.
        skip = [[1] + [0] * (k - 1) for _ in range(n)]
        take = [[0] * k for _ in range(n)]
        for v in range(n):
            take[v][nums[v] % k] = 1
        for v in range(n - 1, 0, -1):
            p = parent[v]
            skip[p] = multiply(skip[p], [(a + b) % mod for a, b in zip(skip[v], take[v])])
            take[p] = multiply(take[p], skip[v])
            skip[v] = take[v] = None
        # The empty subset does not count.
        return (skip[0][0] + take[0][0] - 1) % mod
