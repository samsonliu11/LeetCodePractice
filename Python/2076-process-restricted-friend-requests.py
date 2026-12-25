# Time: O(q + n^2) for q requests
# Space: O(n + r) for r restrictions
# Topic: Union-Find, Hash Table, Graph
class Solution:
    def friendRequests(
        self, n: int, restrictions: list[list[int]], requests: list[list[int]]
    ) -> list[bool]:
        group = list(range(n))
        members = [[person] for person in range(n)]
        # hostile[g] holds the groups that g must never join.
        hostile = [set() for _ in range(n)]
        for x, y in restrictions:
            hostile[x].add(y)
            hostile[y].add(x)
        result = []
        for u, v in requests:
            keep, gone = group[u], group[v]
            allowed = gone not in hostile[keep]
            result.append(allowed)
            if not allowed or keep == gone:
                continue
            if len(members[keep]) < len(members[gone]):
                keep, gone = gone, keep
            for person in members[gone]:
                group[person] = keep
            members[keep] += members[gone]
            for other in hostile[gone]:
                hostile[other].discard(gone)
                hostile[other].add(keep)
            hostile[keep] |= hostile[gone]
        return result
