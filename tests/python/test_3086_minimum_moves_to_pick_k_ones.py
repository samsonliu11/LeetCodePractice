import unittest

from helpers import load_solution, rng

module = load_solution("3086-minimum-moves-to-pick-k-ones.py")
solve = module.Solution().minimumMoves


class MinimumMovesToPickKOnesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 1, 0, 0, 0, 1, 1, 0, 0, 1], 3, 1), 3)
        self.assertEqual(solve([0, 0, 0, 0], 2, 3), 4)

    def test_random(self):
        random = rng()

        def search(nums, k, changes):
            n = len(nums)
            layer = set()
            for at in range(n):
                taken = nums[at]
                layer.add((at, tuple(x if i != at else 0 for i, x in enumerate(nums)), taken, changes))
            seen, moves = set(layer), 0
            while True:
                if any(state[2] >= k for state in layer):
                    return moves
                following = set()
                for at, state, taken, left in layer:
                    options = []
                    if left:
                        options += [(j, None) for j in range(n) if j != at and not state[j]]
                    options += [(j, i) for i in range(n) if state[i] for j in (i - 1, i + 1) if 0 <= j < n and not state[j]]
                    for target, source in options:
                        new = list(state)
                        if source is not None:
                            new[source] = 0
                        picked = target == at
                        new[target] = 0 if picked else 1
                        following.add((at, tuple(new), taken + picked, left - (source is None)))
                layer = following - seen
                seen |= layer
                moves += 1

        for _ in range(120):
            nums = [random.randint(0, 1) for _ in range(random.randint(2, 5))]
            changes = random.randint(0, 2)
            if changes + sum(nums):
                k = random.randint(1, min(4, changes + sum(nums)))
                self.assertEqual(solve(nums, k, changes), search(nums, k, changes))


if __name__ == "__main__":
    unittest.main()
