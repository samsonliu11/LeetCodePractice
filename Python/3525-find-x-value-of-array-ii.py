# Time: O((n + q log n) * k)
# Space: O(n * k)
# Topic: Segment Tree, Math, Counting
class Solution:
    def resultArray(self, nums: list[int], k: int, queries: list[list[int]]) -> list[int]:
        n = len(nums)
        leaves = 1 << (n - 1).bit_length()
        # product[v] mod k, and counts[v][r]: prefixes of the segment with product r.
        product = [1 % k] * (2 * leaves)
        counts = [None] * leaves + [[int(value % k == r) for r in range(k)] for value in nums]
        counts += [[0] * k for _ in range(leaves - n)]
        product[leaves:leaves + n] = [value % k for value in nums]
        # Residue r of the right part becomes (left product * r) mod k.
        shifted = [[p * r % k for r in range(k)] for p in range(k)]

        def join(v):
            left, right = 2 * v, 2 * v + 1
            total = counts[left][:]
            for target, count in zip(shifted[product[left]], counts[right]):
                total[target] += count
            counts[v] = total
            product[v] = shifted[product[left]][product[right]]

        for v in range(leaves - 1, 0, -1):
            join(v)
        result = []
        for index, value, start, x in queries:
            v = index + leaves
            value %= k
            if product[v] != value:
                product[v] = value
                counts[v] = [int(value == r) for r in range(k)]
                while v > 1:
                    v >>= 1
                    join(v)
            # The segments covering [start, end) are met from left to right when climbing.
            v, running, found = start + leaves, 1 % k, 0
            while True:
                for target, count in zip(shifted[running], counts[v]):
                    if target == x:
                        found += count
                running = shifted[running][product[v]]
                while v & 1:
                    v >>= 1
                if not v:
                    break
                v += 1
            result.append(found)
        return result
