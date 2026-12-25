# Time: O(n)
# Space: O(1)
# Topic: Counting, String
class Solution:
    def uniqueLetterString(self, s: str) -> int:
        # For each letter: its last position, and how many substrings ending here have it once.
        last, once = {}, {}
        total = running = 0
        for i, letter in enumerate(s):
            fresh = i - last.get(letter, -1)
            running += fresh - once.get(letter, 0)
            last[letter], once[letter] = i, fresh
            total += running
        return total
