import unittest
from collections import Counter

from helpers import load_solution, rng

module = load_solution("0726-number-of-atoms.py")
solve = module.Solution().countOfAtoms


def random_formula(random, depth):
    """Returns a formula together with its atom counts."""
    formula, counts = "", Counter()
    for _ in range(random.randint(1, 3)):
        if depth and random.random() < 0.4:
            inner, inner_counts = random_formula(random, depth - 1)
            unit = f"({inner})"
        else:
            unit = random.choice(("H", "He", "O", "Mg", "M", "Uuo"))
            inner_counts = Counter({unit: 1})
        times = random.choice((1, 1, 2, 3, 12))
        formula += unit + (str(times) if times > 1 else "")
        for atom, count in inner_counts.items():
            counts[atom] += count * times
    return formula, counts


class NumberOfAtomsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve("H2O"), "H2O")
        self.assertEqual(solve("Mg(OH)2"), "H2MgO2")
        self.assertEqual(solve("K4(ON(SO3)2)2"), "K4N2O14S4")
        self.assertEqual(solve("Be32"), "Be32")
        self.assertEqual(solve("(H)"), "H")

    def test_random(self):
        random = rng()
        for _ in range(3000):
            formula, counts = random_formula(random, 3)
            expected = "".join(a + (str(c) if c > 1 else "") for a, c in sorted(counts.items()))
            self.assertEqual(solve(formula), expected)

    def test_long(self):
        self.assertEqual(solve("H" * 1000), "H1000")
        self.assertEqual(solve("(" * 499 + "He" + ")" * 499), "He")


if __name__ == "__main__":
    unittest.main()
