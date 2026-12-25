import unittest

from helpers import load_solution, rng

module = load_solution("2193-minimum-number-of-moves-to-make-palindrome.py")
solve = module.Solution().minMovesToMakePalindrome


class MinimumNumberOfMovesToMakePalindromeTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('aabb'), 2)
        self.assertEqual(solve('letelt'), 2)

    def test_random(self):
        random = rng()
        for _ in range(300):
            half = random.choices("abc", k=random.randint(1, 3))
            letters = half + half + random.choices("abcd", k=random.randint(0, 1))
            random.shuffle(letters)
            start = "".join(letters)
            layer, seen, steps = {start}, {start}, 0
            while not any(t == t[::-1] for t in layer):
                layer = {t[:i] + t[i + 1] + t[i] + t[i + 2:] for t in layer for i in range(len(t) - 1)} - seen
                seen |= layer
                steps += 1
            self.assertEqual(solve(start), steps)


if __name__ == "__main__":
    unittest.main()
