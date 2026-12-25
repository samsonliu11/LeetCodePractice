import unittest

from helpers import load_solution, rng

module = load_solution("3906-count-good-integers-on-a-grid-path.py")
solve = module.Solution().countGoodIntegersOnPath


class CountGoodIntegersOnAGridPathTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(8, 10, 'DDDRRR'), 2)
        self.assertEqual(solve(123456789, 123456790, 'DDRRDR'), 1)
        self.assertEqual(solve(1288561398769758, 1288561398769758, 'RRRDDD'), 0)

    def test_random(self):
        random = rng()
        for _ in range(300):
            directions = "".join(random.sample("DDDRRR", 6))
            path, place = [0], 0
            for direction in directions:
                place += 4 if direction == "D" else 1
                path.append(place)
            low = random.choice((1, 10**15, 1111222233334444, random.randint(1, 9 * 10**15 - 3000)))
            high = low + random.randint(0, 2000)
            expected = 0
            for x in range(low, high + 1):
                digits = [f"{x:016}"[p] for p in path]
                expected += digits == sorted(digits)
            self.assertEqual(solve(low, high, directions), expected)


if __name__ == "__main__":
    unittest.main()
