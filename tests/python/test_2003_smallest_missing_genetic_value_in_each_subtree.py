import unittest

from helpers import load_solution, rng, timed

module = load_solution("2003-smallest-missing-genetic-value-in-each-subtree.py")
solve = module.Solution().smallestMissingValueSubtree


def brute(parents, nums):
    values = [{x} for x in nums]
    for _ in nums:
        for node in range(1, len(nums)):
            values[parents[node]] |= values[node]
    return [next(x for x in range(1, len(nums) + 2) if x not in seen) for seen in values]


def random_parents(random, n):
    names = list(range(1, n))
    random.shuffle(names)
    names = [0] + names
    parents = [-1] * n
    for i in range(1, n):
        parents[names[i]] = names[random.randrange(i)]
    return parents


class SmallestMissingGeneticValueInEachSubtreeTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([-1, 0, 0, 2], [1, 2, 3, 4]), [5, 1, 1, 1])
        self.assertEqual(solve([-1, 0, 1, 0, 3, 3], [5, 4, 6, 2, 1, 3]), [7, 1, 1, 4, 2, 1])
        self.assertEqual(
            solve([-1, 2, 3, 0, 2, 4, 1], [2, 3, 4, 5, 6, 7, 8]),
            [1, 1, 1, 1, 1, 1, 1],
        )

    def test_random(self):
        random = rng()
        for _ in range(1500):
            n = random.randint(2, 10)
            parents = random_parents(random, n)
            nums = random.sample(range(1, n + random.randint(1, 3)), n)
            self.assertEqual(solve(parents, nums), brute(parents, nums))

    def test_large(self):
        n = 10**5
        result, seconds = timed(solve, [-1, *range(n - 1)], list(range(n, 0, -1)))
        self.assertEqual(result, list(range(n + 1, 1, -1)))
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
