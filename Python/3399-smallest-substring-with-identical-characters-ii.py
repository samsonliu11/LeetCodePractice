# Time: O(n log n)
# Space: O(n)
# Topic: Binary Search, Greedy, String
from itertools import groupby


class Solution:
    def minLength(self, s: str, numOps: int) -> int:
        # Runs of length 1 are possible only for an alternating string.
        odd = sum(int(c) == i % 2 for i, c in enumerate(s))
        if min(odd, len(s) - odd) <= numOps:
            return 1
        runs = [len(list(group)) for _, group in groupby(s)]
        low, high = 2, max(runs)
        while low < high:
            limit = (low + high) // 2
            # Flipping every (limit + 1)-th entry breaks a run without joining its neighbours.
            if sum(run // (limit + 1) for run in runs) <= numOps:
                high = limit
            else:
                low = limit + 1
        return low
