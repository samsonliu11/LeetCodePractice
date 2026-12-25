import unittest

from helpers import load_solution, rng

module = load_solution("3337-total-characters-in-string-after-transformations-ii.py")
solve = module.Solution().lengthAfterTransformations


class TotalCharactersInStringAfterTransformationsIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('abcyy', 2, [1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2]), 7)
        self.assertEqual(solve('azbk', 1, [2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2]), 8)

    def test_random(self):
        random = rng()
        for _ in range(60):
            nums = [random.randint(1, 25) for _ in range(26)]
            s = "".join(random.choices("abcxyz", k=random.randint(1, 10)))
            t = random.randint(1, 40)
            counts = [s.count(chr(97 + i)) for i in range(26)]
            for _ in range(t):
                following = [0] * 26
                for i, count in enumerate(counts):
                    for step in range(1, nums[i] + 1):
                        following[(i + step) % 26] += count
                counts = following
            self.assertEqual(solve(s, t, nums), sum(counts) % (10**9 + 7))

    def test_uniform(self):
        self.assertEqual(solve("a", 10**9, [25] * 26), pow(25, 10**9, 10**9 + 7))


if __name__ == "__main__":
    unittest.main()
