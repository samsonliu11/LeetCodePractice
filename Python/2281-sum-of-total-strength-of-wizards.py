# Time: O(n)
# Space: O(n)
# Topic: Monotonic Stack, Prefix Sum
class Solution:
    def totalStrength(self, strength: list[int]) -> int:
        # Groups of start positions that share the minimum of strength[start..end]:
        # (minimum, number of starts, sum of the prefix sums before those starts).
        groups = []
        # Over all starts: sum of minimums, and sum of minimum * prefix before the start.
        minimums = weighted = 0
        prefix = total = 0
        for value in strength:
            starts, before = 1, prefix
            while groups and groups[-1][0] >= value:
                low, count, prefixes = groups.pop()
                minimums -= low * count
                weighted -= low * prefixes
                starts += count
                before += prefixes
            groups.append((value, starts, before))
            minimums += value * starts
            weighted += value * before
            prefix += value
            # Each start contributes minimum * (prefix through end - prefix before start).
            total += minimums * prefix - weighted
        return total % (10**9 + 7)
