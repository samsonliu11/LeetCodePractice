# Time: O(h * 2^n * n) for h hats and n people
# Space: O(2^n)
# Topic: Dynamic Programming, Bitmask
class Solution:
    def numberWays(self, hats: list[list[int]]) -> int:
        fans = [[] for _ in range(41)]
        for person, liked in enumerate(hats):
            for hat in liked:
                fans[hat].append(1 << person)
        everyone = (1 << len(hats)) - 1
        # ways[mask]: assignments of the hats seen so far to exactly the people in mask.
        ways = [1] + [0] * everyone
        for people in fans:
            # Descending masks hand out each hat at most once.
            for mask in range(everyone, 0, -1):
                for person in people:
                    if mask & person:
                        ways[mask] += ways[mask ^ person]
        return ways[everyone] % (10**9 + 7)
