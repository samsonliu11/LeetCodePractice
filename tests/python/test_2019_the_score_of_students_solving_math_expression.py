import unittest

from helpers import load_solution, rng, timed

module = load_solution("2019-the-score-of-students-solving-math-expression.py")
solve = module.Solution().scoreOfStudents


class TheScoreOfStudentsSolvingMathExpressionTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('7+3*1*2', [20, 13, 42]), 7)
        self.assertEqual(solve('3+5*2', [13, 0, 10, 13, 13, 16, 16]), 19)
        self.assertEqual(solve('6+0*1', [12, 9, 6, 4, 8, 6]), 10)

    def test_random(self):
        random = rng()

        def results(tokens):
            if len(tokens) == 1:
                return {int(tokens[0])}
            found = set()
            for i in range(1, len(tokens), 2):
                for a in results(tokens[:i]):
                    for b in results(tokens[i + 1:]):
                        found.add(a + b if tokens[i] == "+" else a * b)
            return found

        for _ in range(150):
            s = str(random.randint(0, 9))
            for _ in range(random.randint(1, 6)):
                s += random.choice("+*") + str(random.randint(0, 9))
            correct = eval(s)
            if correct > 1000:
                continue
            reachable = results(s)
            answers = list(range(1001))
            expected = sum(5 if x == correct else 2 if x in reachable else 0 for x in answers)
            self.assertEqual(solve(s, answers), expected)

    def test_large(self):
        _, seconds = timed(solve, "+".join(["1*2"] * 8), [16] * 10000)
        self.assertLess(seconds, 4)


if __name__ == "__main__":
    unittest.main()
