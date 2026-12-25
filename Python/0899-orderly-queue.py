# Time: O(n log n) for k > 1, O(n^2) for k = 1
# Space: O(n)
# Topic: Math, Sorting, String
class Solution:
    def orderlyQueue(self, s: str, k: int) -> str:
        # Two movable letters allow adjacent swaps, hence any order; one allows only rotations.
        if k > 1:
            return "".join(sorted(s))
        return min(s[i:] + s[:i] for i in range(len(s)))
