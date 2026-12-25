# Time: O(a * n) for alphabet size a
# Space: O(a * n)
# Topic: Counting, Enumeration, String
from operator import mul


class Solution:
    def countMagicalPairs(self, s: str) -> int:

        def profiles(text):
            # Entry d - 1 at i: substrings ending at i with d distinct letters.
            letters, gaps, found = [], [], []
            for c in text:
                # gaps[d]: starts giving d + 1 distinct letters; those before the old copy of c lose one.
                at = letters.index(c) if c in letters else -1
                gap = 0
                if at >= 0:
                    letters.pop(at)
                    gap = gaps.pop(at)
                letters.insert(0, c)
                gaps.insert(0, 1)
                gaps[max(at, 0)] += gap
                found.append(gaps[:])
            return found

        ending, starting = profiles(s), profiles(s[::-1])[::-1]
        return sum(sum(map(mul, left, right)) for left, right in zip(ending, starting[1:]))
