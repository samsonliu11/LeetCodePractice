# Time: O(n log n)
# Space: O(n)
# Topic: Geometry, Sweep Line, Segment Tree
class Solution:
    def rectangleArea(self, rectangles: list[list[int]]) -> int:
        ys = sorted({y for _, y1, _, y2 in rectangles for y in (y1, y2)})
        index = {y: i for i, y in enumerate(ys)}
        events = []
        for x1, y1, x2, y2 in rectangles:
            events.append((x1, 1, index[y1], index[y2]))
            events.append((x2, -1, index[y1], index[y2]))
        events.sort()
        # layers counts rectangles assigned to exactly this node; covered is the union length below it.
        layers = [0] * (4 * len(ys))
        covered = [0] * (4 * len(ys))

        def update(node: int, left: int, right: int, low: int, high: int, change: int) -> None:
            if low <= left and right <= high:
                layers[node] += change
            else:
                middle = (left + right) // 2
                if low < middle:
                    update(2 * node, left, middle, low, high, change)
                if high > middle:
                    update(2 * node + 1, middle, right, low, high, change)
            # Removals mirror earlier insertions, so counts never need to be pushed down.
            if layers[node]:
                covered[node] = ys[right] - ys[left]
            elif right - left == 1:
                covered[node] = 0
            else:
                covered[node] = covered[2 * node] + covered[2 * node + 1]

        area = previous = 0
        for x, change, low, high in events:
            area += covered[1] * (x - previous)
            previous = x
            update(1, 0, len(ys) - 1, low, high, change)
        return area % (10**9 + 7)
