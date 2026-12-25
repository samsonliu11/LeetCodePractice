# Time: O(n log n)
# Space: O(n)
# Topic: Fenwick Tree, Simulation
from typing import List


class Solution:
    def resultArray(self, nums: List[int]) -> List[int]:
        # Ranks descend with value, so a Fenwick prefix below a rank counts greater elements.
        rank = {value: i for i, value in enumerate(sorted(set(nums), reverse=True), 1)}
        size = len(rank)
        arrays, trees = ([], []), ([0] * (size + 1), [0] * (size + 1))

        def append(side: int, value: int) -> None:
            arrays[side].append(value)
            tree, i = trees[side], rank[value]
            while i <= size:
                tree[i] += 1
                i += i & -i

        append(0, nums[0])
        append(1, nums[1])
        first, second = trees
        for value in nums[2:]:
            # Positive favors the first array, negative the second.
            lead, i = 0, rank[value] - 1
            while i:
                lead += first[i] - second[i]
                i &= i - 1
            lead = lead or len(arrays[1]) - len(arrays[0])
            append(0 if lead >= 0 else 1, value)
        return arrays[0] + arrays[1]
