import unittest

from helpers import load_solution, rng, timed

module = load_solution("1923-longest-common-subpath.py")
solve = module.Solution().longestCommonSubpath


def brute(paths):
    first = paths[0]
    texts = ["," + ",".join(map(str, path)) + "," for path in paths]
    return max((j - i for i in range(len(first)) for j in range(i + 1, len(first) + 1)
                if all("," + ",".join(map(str, first[i:j])) + "," in text for text in texts)),
               default=0)


def random_path(random, n, size):
    path = [random.randrange(n)]
    while len(path) < size:
        path.append((path[-1] + random.randrange(1, n)) % n)
    return path


class LongestCommonSubpathTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(5, [[0, 1, 2, 3, 4], [2, 3, 4], [4, 0, 1, 2, 3]]), 2)
        self.assertEqual(solve(3, [[0], [1], [2]]), 0)
        self.assertEqual(solve(5, [[0, 1, 2, 3, 4], [4, 3, 2, 1, 0]]), 1)

    def test_random(self):
        random = rng()
        for _ in range(1500):
            n = random.randint(2, 4)
            paths = [random_path(random, n, random.randint(1, 12)) for _ in range(random.randint(2, 4))]
            self.assertEqual(solve(n, paths), brute(paths), paths)

    def test_large(self):
        random = rng()
        path = random_path(random, 10**5, 50000)
        result, seconds = timed(solve, 10**5, [path, path[:]])
        self.assertEqual(result, 50000)
        self.assertLess(seconds, 6)
        self.assertEqual(solve(2, [[0, 1] * 25000, [1, 0] * 25000]), 49999)
        self.assertEqual(solve(10**5, [[i] for i in range(10**5)]), 0)


if __name__ == "__main__":
    unittest.main()
