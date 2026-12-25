import unittest

from helpers import load_solution, rng

module = load_solution("2262-total-appeal-of-a-string.py")
solve = module.Solution().appealSum


class TotalAppealOfAStringTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('abbca'), 28)
        self.assertEqual(solve('code'), 20)

    def test_random(self):
        random = rng()
        for _ in range(500):
            s = "".join(random.choices("abcd", k=random.randint(1, 15)))
            expected = sum(len(set(s[i:j])) for i in range(len(s)) for j in range(i + 1, len(s) + 1))
            self.assertEqual(solve(s), expected)


if __name__ == "__main__":
    unittest.main()
