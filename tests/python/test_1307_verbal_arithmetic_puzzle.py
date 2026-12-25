import unittest
from itertools import permutations

from helpers import load_solution, rng, timed

module = load_solution("1307-verbal-arithmetic-puzzle.py")
solve = module.Solution().isSolvable


def brute(words, result):
    letters = sorted(set("".join(words) + result))
    for digits in permutations("0123456789", len(letters)):
        table = str.maketrans(dict(zip(letters, digits)))
        numbers = [word.translate(table) for word in (*words, result)]
        if all(len(x) == 1 or x[0] != "0" for x in numbers):
            *addends, total = map(int, numbers)
            if sum(addends) == total:
                return True
    return False


class VerbalArithmeticPuzzleTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(['SEND', 'MORE'], 'MONEY'), True)
        self.assertEqual(solve(['SIX', 'SEVEN', 'SEVEN'], 'TWENTY'), True)
        self.assertEqual(solve(['LEET', 'CODE'], 'POINT'), False)

    def test_random(self):
        random = rng()
        outcomes = set()
        for _ in range(250):
            letters = "ABCD"[:random.randint(2, 4)]
            words = ["".join(random.choices(letters, k=random.randint(1, 3)))
                     for _ in range(random.randint(2, 4))]
            result = "".join(random.choices(letters, k=random.randint(2, 4)))
            outcomes.add(brute(words, result))
            self.assertEqual(solve(words, result), brute(words, result), (words, result))
        self.assertEqual(outcomes, {True, False})

    def test_large(self):
        for words, result in ((["SIX", "SEVEN", "SEVEN"], "TWENTY"),
                              (["ABCDEFG", "HIJABCD", "EFGHIJA"], "BCDEFGH")):
            _, seconds = timed(solve, words, result)
            self.assertLess(seconds, 8)


if __name__ == "__main__":
    unittest.main()
