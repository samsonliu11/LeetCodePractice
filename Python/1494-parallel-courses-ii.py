# Time: O(2^n * C(n, k))
# Space: O(2^n)
# Topic: Bitmask DP


from itertools import combinations


class Solution:
    def minNumberOfSemesters(self, n: int, relations: list[list[int]], k: int) -> int:
        prereq = [0] * n
        for a, b in relations:
            prereq[b - 1] |= 1 << (a - 1)
        full = (1 << n) - 1
        seen = [False] * (1 << n)
        seen[0] = True
        frontier = [0]
        semesters = 0
        while not seen[full]:
            semesters += 1
            nxt = []
            for mask in frontier:
                avail = [i for i in range(n) if not mask >> i & 1 and prereq[i] & mask == prereq[i]]
                # A larger finished set never needs more semesters, so take as many as allowed.
                if len(avail) <= k:
                    picks = [avail]
                else:
                    picks = combinations(avail, k)
                for pick in picks:
                    new = mask
                    for i in pick:
                        new |= 1 << i
                    if not seen[new]:
                        seen[new] = True
                        nxt.append(new)
            frontier = nxt
        return semesters
