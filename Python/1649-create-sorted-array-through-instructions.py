# Time: O(n log V) for maximum value V
# Space: O(V)
# Topic: Fenwick Tree
from typing import List


class Solution:
    def createSortedArray(self, instructions: List[int]) -> int:
        size = max(instructions) + 1
        tree = [0] * size
        occurrences = [0] * size
        cost = 0
        for inserted, value in enumerate(instructions):
            less = 0
            node = value - 1
            while node > 0:
                less += tree[node]
                node &= node - 1
            cost += min(less, inserted - less - occurrences[value])
            occurrences[value] += 1
            node = value
            while node < size:
                tree[node] += 1
                node += node & -node
        return cost % (10**9 + 7)
