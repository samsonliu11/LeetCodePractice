# Time: O(n^2)
# Space: O(n^2)
# Topic: Recursion, String, Sorting
class Solution:
    def makeLargestSpecial(self, s: str) -> str:
        # Reading 1 as '(' and 0 as ')', swaps reorder the balanced blocks at every nesting level.
        blocks = []
        balance = start = 0
        for i, bit in enumerate(s):
            balance += 1 if bit == '1' else -1
            if balance == 0:
                blocks.append('1' + self.makeLargestSpecial(s[start + 1:i]) + '0')
                start = i + 1
        return ''.join(sorted(blocks, reverse=True))
