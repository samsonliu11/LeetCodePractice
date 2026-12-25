# Time: O(n * m * log v) for values up to v, usually far less
# Space: O(n)
# Topic: Dynamic Programming, Bit Manipulation, Sliding Window
class Solution:
    def minimumValueSum(self, nums: list[int], andValues: list[int]) -> int:
        far = float("inf")
        # best[i]: least sum when the first i numbers form the parts handled so far.
        best = [0] + [far] * len(nums)
        for wanted in andValues:
            following, groups = [far], []
            for i, x in enumerate(nums):
                # groups: (AND from the part's start, least cost before it), one entry per AND value.
                groups.append((x, best[i]))
                merged = []
                for value, cost in groups:
                    value &= x
                    if value & wanted != wanted:
                        continue
                    if merged and merged[-1][0] == value:
                        merged[-1] = value, min(merged[-1][1], cost)
                    else:
                        merged.append((value, cost))
                groups = merged
                # Later starts have larger ANDs, so an exact match comes first.
                exact = groups and groups[0][0] == wanted
                following.append(groups[0][1] + x if exact else far)
            best = following
        return best[-1] if best[-1] < far else -1
