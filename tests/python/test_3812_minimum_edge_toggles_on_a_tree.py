import unittest

from helpers import load_solution, rng, timed

module = load_solution("3812-minimum-edge-toggles-on-a-tree.py")
solve = module.Solution().minimumFlips


class MinimumEdgeTogglesOnATreeTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(3, [[0, 1], [1, 2]], '010', '100'), [0])
        self.assertEqual(solve(7, [[0, 1], [1, 2], [2, 3], [3, 4], [3, 5], [1, 6]], '0011000', '0010001'), [1, 2, 5])
        self.assertEqual(solve(2, [[0, 1]], '00', '01'), [-1])

    def test_random(self):
        random = rng()
        for _ in range(500):
            n = random.randint(2, 8)
            edges = [random.sample([v, random.randrange(v)], 2) for v in range(1, n)]
            random.shuffle(edges)
            start, target = ("".join(random.choices("01", k=n)) for _ in range(2))
            goal, found = int(start, 2) ^ int(target, 2), []
            for mask in range(1 << (n - 1)):
                state = 0
                for i, (a, b) in enumerate(edges):
                    if mask >> i & 1:
                        state ^= 1 << (n - 1 - a) | 1 << (n - 1 - b)
                if state == goal:
                    found.append([i for i in range(n - 1) if mask >> i & 1])
            expected = min(found, key=len) if found else [-1]
            self.assertEqual(solve(n, edges, start, target), expected)

    def test_large(self):
        n = 100000
        edges = [[v, v + 1] for v in range(n - 1)]
        result, seconds = timed(solve, n, edges, "0" * n, "1" + "0" * (n - 2) + "1")
        self.assertEqual(result, list(range(n - 1)))
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
