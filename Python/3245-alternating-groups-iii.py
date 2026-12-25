# Time: O(n + q log n + s * q) for s the cost of shifting a sorted list
# Space: O(n)
# Topic: Fenwick Tree, Binary Search, Array
from bisect import bisect_left


class Solution:
    def numberOfAlternatingGroups(self, colors: list[int], queries: list[list[int]]) -> list[int]:
        n = len(colors)
        # breaks: sorted tiles whose successor has the same color; they delimit the runs.
        breaks = [i for i in range(n) if colors[i] == colors[i + 1 - n]]
        runs, tiles = [0] * (n + 1), [0] * (n + 1)

        def record(length, change):
            # Fenwick trees over n - length, so prefixes collect the long runs.
            i, amount = n - length + 1, change * length
            while i <= n:
                runs[i] += change
                tiles[i] += amount
                i += i & -i

        for i, tile in enumerate(breaks):
            record((tile - breaks[i - 1] - 1) % n + 1, 1)

        def toggle(tile):
            i = bisect_left(breaks, tile)
            present = i < len(breaks) and breaks[i] == tile
            if present:
                breaks.pop(i)
            change = -1 if present else 1
            if breaks:
                before, after = breaks[i - 1], breaks[i % len(breaks)]
                record((tile - before - 1) % n + 1, change)
                record((after - tile - 1) % n + 1, change)
                record((after - before - 1) % n + 1, -change)
            else:
                record(n, change)
            if not present:
                breaks.insert(i, tile)

        answer = []
        for query in queries:
            if query[0] == 2:
                _, tile, color = query
                if colors[tile] != color:
                    colors[tile] = color
                    toggle((tile - 1) % n)
                    toggle(tile)
            elif not breaks:
                answer.append(n)
            else:
                # A run of L tiles holds L - size + 1 groups.
                size = query[1]
                i, count, total = n - size + 1, 0, 0
                while i:
                    count += runs[i]
                    total += tiles[i]
                    i &= i - 1
                answer.append(total - count * (size - 1))
        return answer
