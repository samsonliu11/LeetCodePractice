import unittest
from itertools import permutations

from helpers import load_solution, timed

module = load_solution("0773-sliding-puzzle.py")
solve = module.Solution().slidingPuzzle


def all_distances():
    """Relaxes distances over the full state graph from the solved board."""
    goal = (1, 2, 3, 4, 5, 0)
    distance, layer = {goal: 0}, [goal]
    while layer:
        following = []
        for state in layer:
            gap = state.index(0)
            for other in range(6):
                if abs(gap // 3 - other // 3) + abs(gap % 3 - other % 3) == 1:
                    moved = list(state)
                    moved[gap], moved[other] = moved[other], 0
                    if tuple(moved) not in distance:
                        distance[tuple(moved)] = distance[state] + 1
                        following.append(tuple(moved))
        layer = following
    return distance


class SlidingPuzzleTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[1, 2, 3], [4, 0, 5]]), 1)
        self.assertEqual(solve([[1, 2, 3], [5, 4, 0]]), -1)
        self.assertEqual(solve([[4, 1, 2], [5, 0, 3]]), 5)
        self.assertEqual(solve([[1, 2, 3], [4, 5, 0]]), 0)

    def test_all_boards(self):
        distance = all_distances()
        self.assertEqual(len(distance), 360)

        def run():
            for state in permutations(range(6)):
                self.assertEqual(solve([list(state[:3]), list(state[3:])]), distance.get(state, -1), state)
        self.assertLess(timed(run)[1], 5)


if __name__ == "__main__":
    unittest.main()
