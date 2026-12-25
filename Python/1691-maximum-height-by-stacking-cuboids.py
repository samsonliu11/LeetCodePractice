# Time: O(n^2)
# Space: O(n)
# Topic: Dynamic Programming, Sorting
from typing import List


class Solution:
    def maxHeight(self, cuboids: List[List[int]]) -> int:
        # With sorted sides, the largest side can always be the height, and fitting still holds.
        boxes = sorted(sorted(box) for box in cuboids)
        tallest = []
        for i, (a, b, c) in enumerate(boxes):
            # The first sides are already in order.
            above = max((tallest[j] for j in range(i) if boxes[j][1] <= b and boxes[j][2] <= c),
                        default=0)
            tallest.append(above + c)
        return max(tallest)
