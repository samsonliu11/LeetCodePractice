# Time: O((r + c)^2) for destination row r and column c
# Space: O(r + c)
# Topic: Math, Combinatorics
from math import comb


class Solution:
    def kthSmallestPath(self, destination: list[int], k: int) -> str:
        down, right = destination
        path = []
        while down and right:
            # All paths that go right first come before those that go down first.
            right_first = comb(down + right - 1, down)
            if k <= right_first:
                path.append("H")
                right -= 1
            else:
                k -= right_first
                path.append("V")
                down -= 1
        return "".join(path) + "H" * right + "V" * down
