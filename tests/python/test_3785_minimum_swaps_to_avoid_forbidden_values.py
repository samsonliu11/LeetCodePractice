import unittest

from helpers import load_solution, rng

module = load_solution("3785-minimum-swaps-to-avoid-forbidden-values.py")
solve = module.Solution().minSwaps


class MinimumSwapsToAvoidForbiddenValuesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 3], [3, 2, 1]), 1)
        self.assertEqual(solve([4, 6, 6, 5], [4, 6, 5, 5]), 2)
        self.assertEqual(solve([7, 7], [8, 7]), -1)
        self.assertEqual(solve([1, 2], [2, 1]), 0)

    def test_random(self):
        random = rng()
        for _ in range(500):
            n = random.randint(1, 6)
            nums, forbidden = ([random.randint(1, 4) for _ in range(n)] for _ in range(2))
            layer, seen, steps, expected = {tuple(nums)}, {tuple(nums)}, 0, -1
            while layer:
                if any(all(x != y for x, y in zip(state, forbidden)) for state in layer):
                    expected = steps
                    break
                following = set()
                for state in layer:
                    for i in range(n):
                        for j in range(i):
                            new = list(state)
                            new[i], new[j] = new[j], new[i]
                            following.add(tuple(new))
                layer = following - seen
                seen |= layer
                steps += 1
            self.assertEqual(solve(nums, forbidden), expected)


if __name__ == "__main__":
    unittest.main()
