# Time: O(n + log p) for modulus p
# Space: O(n)
# Topic: Tree, Combinatorics, Counting
from typing import List


class Solution:
    def waysToBuildRooms(self, prevRoom: List[int]) -> int:
        mod = 10**9 + 7
        n = len(prevRoom)
        children = [0] * n
        for previous in prevRoom[1:]:
            children[previous] += 1

        # Strip leaves inwards, so each subtree size is final when its room is reached.
        size = [1] * n
        orders = sizes = 1
        leaves = [room for room in range(n) if not children[room]]
        for built, room in enumerate(leaves, 1):
            # A random order respects the plan with probability 1 / (product of subtree sizes).
            orders = orders * built % mod
            sizes = sizes * size[room] % mod
            previous = prevRoom[room]
            if previous >= 0:
                size[previous] += size[room]
                children[previous] -= 1
                if not children[previous]:
                    leaves.append(previous)
        return orders * pow(sizes, -1, mod) % mod
