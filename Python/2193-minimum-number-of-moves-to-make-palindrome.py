# Time: O(n^2)
# Space: O(n)
# Topic: Two Pointers, Greedy, String
class Solution:
    def minMovesToMakePalindrome(self, s: str) -> int:
        letters, moves = list(s), 0
        while letters:
            # Match the last letter with its leftmost copy, moved to the front.
            i = letters.index(letters[-1])
            if i == len(letters) - 1:
                # No partner: this is the middle letter, i // 2 steps from its place.
                moves += i // 2
            else:
                moves += i
                letters.pop(i)
            letters.pop()
        return moves
