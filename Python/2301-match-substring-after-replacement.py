# Time: O(n * m / w + d) for word size w and d mappings
# Space: O(a * n / w) for alphabet size a
# Topic: String Matching, Bit Manipulation, String
class Solution:
    def matchReplacement(self, s: str, sub: str, mappings: list[list[str]]) -> bool:
        where = {}
        for i, c in enumerate(s):
            where[c] = where.get(c, 0) | 1 << i
        # accept[c]: positions of s that a pattern character c can match.
        accept = dict(where)
        for old, new in mappings:
            accept[old] = accept.get(old, 0) | where.get(new, 0)
        starts = (1 << (len(s) - len(sub) + 1)) - 1
        for j, c in enumerate(sub):
            starts &= accept.get(c, 0) >> j
        return starts > 0
