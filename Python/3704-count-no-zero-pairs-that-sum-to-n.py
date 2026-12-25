# Time: O(log n)
# Space: O(1)
# Topic: Digit DP, Math, Dynamic Programming
from collections import Counter


class Solution:
    def countNoZeroPairs(self, n: int) -> int:
        # pairs[r][s]: ways for r running numbers to show nonzero digits with sum s.
        pairs = [[1], [0] + [1] * 9, [0, 0] + [9 - abs(s - 10) for s in range(2, 19)]]
        # State: carry and how many of the two numbers still have digits.
        ways = Counter({(0, 2): 1})
        for i, c in enumerate(reversed(str(n))):
            following = Counter()
            for (carry, running), count in ways.items():
                for left in range(running + 1) if i else (2,):
                    # Either of the two numbers may be the one to end.
                    choices = 2 if running == 2 and left == 1 else 1
                    for s in range(int(c) - carry, len(pairs[left]), 10):
                        if s >= 0:
                            following[(s + carry) // 10, left] += count * choices * pairs[left][s]
            ways = following
        return sum(count for (carry, _), count in ways.items() if not carry)
