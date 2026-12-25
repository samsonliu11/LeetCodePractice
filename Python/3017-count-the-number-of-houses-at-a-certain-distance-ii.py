# Time: O(n)
# Space: O(n)
# Topic: Prefix Sum, Counting, Graph
class Solution:
    def countOfPairs(self, n: int, x: int, y: int) -> list[int]:
        x, y = min(x, y), max(x, y)
        if y - x < 2:
            return [2 * (n - k) for k in range(1, n + 1)]
        # The extra street closes a cycle x..y with a tail of houses on each side.
        length, left, right = y - x + 1, x - 1, n - y
        change = [0] * (n + 2)

        def add(low, high, amount):
            if low <= high:
                change[low] += amount
                change[high + 1] -= amount

        # Houses of the cycle at each distance from one fixed cycle house.
        around = [1] + [2] * ((length - 1) // 2) + [1] * (length % 2 == 0)
        for d, houses in enumerate(around):
            if d:
                add(d, d, length * houses)
            for tail in (left, right):
                add(d + 1, d + tail, 2 * houses)
        for tail in (left, right):
            for depth in range(2, tail + 1):
                add(1, depth - 1, 2)
        for depth in range(1, left + 1):
            add(depth + 2, depth + right + 1, 2)
        result, running = [], 0
        for k in range(1, n + 1):
            running += change[k]
            result.append(running)
        return result
