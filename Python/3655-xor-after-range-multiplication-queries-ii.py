# Time: O(n * sqrt(q) + q log M) for the modulus M
# Space: O(n + q)
# Topic: Array, Math, Hash Table, Prefix Sum
from collections import defaultdict
from itertools import repeat
from math import prod
from operator import mod


class Solution:
    def xorAfterQueries(self, nums: list[int], queries: list[list[int]]) -> int:
        prime = 1_000_000_007
        n, rows = len(nums), []
        by_step = defaultdict(list)
        for left, right, step, factor in queries:
            by_step[step].append((left, right, factor))
        for step, updates in by_step.items():
            # Few touched entries are cheaper to update one by one.
            if sum(right - left for left, right, _ in updates) < n * step // 3:
                for left, right, factor in updates:
                    part = nums[left:right + 1:step]
                    nums[left:right + 1:step] = [x * factor % prime for x in part]
                continue
            # A factor starts at left and is divided out at the first chain index past right.
            change = {}
            for left, right, factor in updates:
                end = right - (right - left) % step + step
                change[left] = change.get(left, 1) * factor % prime
                if end < n:
                    change[end] = change.get(end, 1) * pow(factor, -1, prime) % prime
            chains = defaultdict(list)
            for i in sorted(change):
                chains[i % step].append(i)
            # row[i]: product of all factors of this step that apply to index i.
            row = [1] * n
            for points in chains.values():
                factor = 1
                for begin, end in zip(points, points[1:] + [n]):
                    factor = factor * change[begin] % prime
                    row[begin:end:step] = [factor] * len(range(begin, end, step))
            rows.append(row)
            # Multiplying many rows at once needs a single reduction per entry.
            if len(rows) == 16:
                nums = list(map(mod, map(prod, zip(nums, *rows)), repeat(prime)))
                rows.clear()
        nums = list(map(mod, map(prod, zip(nums, *rows)), repeat(prime)))
        result = 0
        for x in nums:
            result ^= x
        return result
