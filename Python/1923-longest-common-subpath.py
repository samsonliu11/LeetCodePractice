# Time: O(s log s) expected for s total cities
# Space: O(s log s)
# Topic: String, Binary Search, Hash Table
class Solution:
    def longestCommonSubpath(self, n: int, paths: list[list[int]]) -> int:
        paths = sorted(paths, key=len)
        flat = [city for path in paths for city in path]
        total, shortest = len(flat), len(paths[0])
        base = max(n, total) + 1

        def joined(left: list[int], right: list[int], shift: int) -> list[int]:
            # Equal pairs of names get equal names, so windows compare exactly, not by hash.
            names = {}
            return [names.setdefault(a * base + b, len(names)) for a, b in zip(left, right[shift:])]

        def shared(names: list[int], length: int) -> bool:
            common, start = None, 0
            for path in paths:
                windows = set(names[start:start + len(path) - length + 1])
                common = windows if common is None else common & windows
                if not common:
                    return False
                start += len(path)
            return True

        # levels[k] names every window of 2^k cities.
        levels = [flat]
        while 2 << len(levels) - 1 <= shortest:
            levels.append(joined(levels[-1], levels[-1], 1 << len(levels) - 1))

        # Common windows of some length imply shorter ones, so the length is built bit by bit.
        length, names = 0, [0] * total
        for k in range(len(levels) - 1, -1, -1):
            if length + (1 << k) <= shortest:
                longer = joined(names, levels[k], length)
                if shared(longer, length + (1 << k)):
                    length, names = length + (1 << k), longer
        return length
