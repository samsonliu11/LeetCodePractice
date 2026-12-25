import unittest

from helpers import load_solution, rng, timed

module = load_solution("2097-valid-arrangement-of-pairs.py")
solve = module.Solution().validArrangement


def is_valid(pairs, arranged):
    return (sorted(map(tuple, pairs)) == sorted(map(tuple, arranged))
            and all(a[1] == b[0] for a, b in zip(arranged, arranged[1:])))


def random_trail(random, length, vertices):
    pairs, at = set(), random.randrange(vertices)
    for _ in range(length):
        to = random.randrange(vertices)
        if to != at and (at, to) not in pairs:
            pairs.add((at, to))
            at = to
    pairs = [list(p) for p in pairs]
    random.shuffle(pairs)
    return pairs


class ValidArrangementOfPairsTest(unittest.TestCase):
    def test_examples(self):
        for pairs in ([[5, 1], [4, 5], [11, 9], [9, 4]], [[1, 3], [3, 2], [2, 1]],
                      [[1, 2], [1, 3], [2, 1]], [[0, 10**9]]):
            self.assertTrue(is_valid(pairs, solve(pairs)))

    def test_random(self):
        random = rng()
        for _ in range(2000):
            pairs = random_trail(random, random.randint(5, 25), random.randint(2, 6))
            if pairs:
                self.assertTrue(is_valid(pairs, solve(pairs)), pairs)

    def test_large(self):
        pairs = random_trail(rng(), 100000, 500)
        result, seconds = timed(solve, pairs)
        self.assertTrue(is_valid(pairs, result))
        self.assertLess(seconds, 2)
        path = [[i, i + 1] for i in range(100000)]
        self.assertEqual(solve(path[::-1]), path)


if __name__ == "__main__":
    unittest.main()
