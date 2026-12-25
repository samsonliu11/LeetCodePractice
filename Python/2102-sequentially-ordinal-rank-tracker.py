# Time: O(log n) comparisons plus an O(n) block move per add, O(1) per get
# Space: O(n)
# Topic: Design, Binary Search, Sorting
from bisect import insort


class SORTracker:
    def __init__(self):
        # Negated scores make ascending order run from the best location to the worst.
        self.ranking = []
        self.queries = 0

    def add(self, name: str, score: int) -> None:
        insort(self.ranking, (-score, name))

    def get(self) -> str:
        self.queries += 1
        return self.ranking[self.queries - 1][1]
