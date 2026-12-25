# Time: O(m * n * 3^n * i * e) for i introverts and e extroverts
# Space: O(3^n * i * e)
# Topic: Dynamic Programming, Bitmask, Matrix
class Solution:
    def getMaxGridHappiness(
        self, m: int, n: int, introvertsCount: int, extrovertsCount: int
    ) -> int:
        rows, cols = max(m, n), min(m, n)
        top = 3 ** (cols - 1)
        # What a new neighbor pair adds: 0 empty, 1 introvert (-30), 2 extrovert (+20).
        change = (0, -30, 20)
        # Cells are filled in reading order. The last `cols` cells form a base-3 number whose
        # leading digit is the cell above the next one and whose final digit is the cell before it.
        best = {(0, introvertsCount, extrovertsCount): 0}
        for cell in range(rows * cols):
            following = {}
            for (profile, introverts, extroverts), total in best.items():
                above = profile // top
                before = profile % 3 if cell % cols else 0
                shifted = profile % top * 3
                options = [((shifted, introverts, extroverts), total)]
                around = change[above] + change[before]
                people = (above > 0) + (before > 0)
                if introverts:
                    options.append(((shifted + 1, introverts - 1, extroverts),
                                    total + 120 + around - 30 * people))
                if extroverts:
                    options.append(((shifted + 2, introverts, extroverts - 1),
                                    total + 40 + around + 20 * people))
                for state, value in options:
                    if value > following.get(state, -1):
                        following[state] = value
            best = following
        return max(best.values())
