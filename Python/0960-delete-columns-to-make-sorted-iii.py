# Time: O(w^2 * n) for w columns and n strings
# Space: O(w)
# Topic: Dynamic Programming, String
class Solution:
    def minDeletionSize(self, strs: list[str]) -> int:
        columns = list(zip(*strs))
        # kept[j]: most columns that can remain when column j is the last of them.
        kept = []
        for j, column in enumerate(columns):
            kept.append(1 + max((kept[i] for i in range(j)
                                 if all(a <= b for a, b in zip(columns[i], column))), default=0))
        return len(columns) - max(kept)
