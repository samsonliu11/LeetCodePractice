# Time: O(n + a^2) for alphabet size a
# Space: O(a)
# Topic: Greedy, String, Intervals
class Solution:
    def maxNumOfSubstrings(self, s: str) -> list[str]:
        first = {c: s.index(c) for c in set(s)}
        last = {c: s.rindex(c) for c in first}

        def close(start):
            # Extend to the last copy of every letter met; fail if one began before start.
            end, inside = last[s[start]], set()
            while True:
                fresh = {c for c in first if c not in inside and s.find(c, start, end + 1) >= 0}
                if not fresh:
                    return end
                if any(first[c] < start for c in fresh):
                    return None
                inside |= fresh
                end = max(end, max(last[c] for c in fresh))

        chosen, begin = [], len(s)
        # Valid substrings are nested or disjoint; from the right the innermost comes first.
        for start in sorted(first.values(), reverse=True):
            end = close(start)
            if end is not None and end < begin:
                chosen.append(s[start:end + 1])
                begin = start
        return chosen
