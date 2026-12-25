import unittest
from fractions import Fraction

from helpers import load_solution, rng

module = load_solution("1776-car-fleet-ii.py")
solve = module.Solution().getCollisionTimes


class CarFleetIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[1, 2], [2, 1], [4, 3], [7, 2]]), [1.0, -1.0, 3.0, -1.0])
        self.assertEqual(solve([[3, 4], [5, 4], [6, 3], [9, 1]]), [2.0, 1.0, 1.5, -1.0])

    def test_random(self):
        random = rng()
        for _ in range(300):
            n = random.randint(1, 7)
            places = sorted(random.sample(range(1, 30), n))
            cars = [[p, random.randint(1, 9)] for p in places]
            # fleets: position at time 0 of the current motion, speed and rearmost-to-front members.
            fleets = [[Fraction(p), v, [i]] for i, (p, v) in enumerate(cars)]
            expected, now = [-1.0] * n, Fraction(0)
            while True:
                gaps = [(b[0] - a[0]) / (a[1] - b[1]) if a[1] > b[1] else None for a, b in zip(fleets, fleets[1:])]
                real = [g for g in gaps if g is not None]
                if not real:
                    break
                step = min(real)
                now += step
                for fleet in fleets:
                    fleet[0] += fleet[1] * step
                merged = [fleets[0]]
                for gap, fleet in zip(gaps, fleets[1:]):
                    if gap == step:
                        expected[merged[-1][2][-1]] = float(now)
                        merged[-1] = [fleet[0], fleet[1], merged[-1][2] + fleet[2]]
                    else:
                        merged.append(fleet)
                fleets = merged
            for a, b in zip(solve(cars), expected):
                self.assertAlmostEqual(a, b, places=6)


if __name__ == "__main__":
    unittest.main()
