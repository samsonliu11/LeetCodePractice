import unittest

from helpers import load_solution, rng, timed

module = load_solution("1982-find-array-given-subset-sums.py")
solve = module.Solution().recoverArray


def subset_sums(nums):
    sums = [0]
    for x in nums:
        sums += [total + x for total in sums]
    return sums


class FindArrayGivenSubsetSumsTest(unittest.TestCase):
    def check(self, nums):
        random = rng()
        sums = subset_sums(nums)
        random.shuffle(sums)
        result, seconds = timed(solve, len(nums), sums)
        self.assertEqual(len(result), len(nums))
        self.assertEqual(sorted(subset_sums(result)), sorted(sums), nums)
        self.assertLess(seconds, 2)

    def test_examples(self):
        self.check([1, 2, -3])
        self.check([0, 0])
        self.check([0, -1, 4, 5])

    def test_random(self):
        random = rng()
        for _ in range(1500):
            top = random.choice((2, 5, 1000))
            self.check([random.randint(-top, top) for _ in range(random.randint(1, 8))])

    def test_large(self):
        random = rng()
        self.check([0] * 15)
        self.check([(-1) ** i * 660 for i in range(15)])
        for _ in range(3):
            self.check([random.randint(-660, 660) for _ in range(15)])


if __name__ == "__main__":
    unittest.main()
