# Time: O(c * mn + c^2) for c colors
# Space: O(c)
# Topic: Graph, Topological Sort, Bitmask
class Solution:
    def isPrintable(self, targetGrid: list[list[int]]) -> bool:
        box = {}
        for r, row in enumerate(targetGrid):
            for c, color in enumerate(row):
                top, left, bottom, right = box.get(color, (r, c, r, c))
                box[color] = top, min(left, c), r, max(right, c)

        # above[color]: colors visible inside its bounding box, which were printed later.
        above = {}
        for color, (top, left, bottom, right) in box.items():
            seen = set()
            for row in targetGrid[top:bottom + 1]:
                seen.update(row[left:right + 1])
            above[color] = seen - {color}

        # Undo the prints from the last one: a color can go once nothing covers it.
        while above:
            free = [color for color, later in above.items() if not later]
            if not free:
                return False
            for color in free:
                del above[color]
            for later in above.values():
                later.difference_update(free)
        return True
