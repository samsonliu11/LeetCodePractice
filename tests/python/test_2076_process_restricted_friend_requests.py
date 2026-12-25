import unittest

from helpers import load_solution, rng, timed

module = load_solution("2076-process-restricted-friend-requests.py")
solve = module.Solution().friendRequests


def brute(n, restrictions, requests):
    label, result = list(range(n)), []
    for u, v in requests:
        merged = [label[u] if g == label[v] else g for g in label]
        result.append(all(merged[x] != merged[y] for x, y in restrictions))
        if result[-1]:
            label = merged
    return result


class ProcessRestrictedFriendRequestsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(3, [[0, 1]], [[0, 2], [2, 1]]), [True, False])
        self.assertEqual(solve(3, [[0, 1]], [[1, 2], [0, 2]]), [True, False])
        self.assertEqual(solve(5, [[0, 1], [1, 2], [2, 3]], [[0, 4], [1, 2], [3, 1], [3, 4]]), [True, False, True, False])

    def test_random(self):
        random = rng()
        for _ in range(1500):
            n = random.randint(2, 9)
            restrictions = [random.sample(range(n), 2) for _ in range(random.randint(0, 6))]
            requests = [random.sample(range(n), 2) for _ in range(random.randint(1, 15))]
            self.assertEqual(solve(n, restrictions, requests), brute(n, restrictions, requests))

    def test_large(self):
        random = rng(1)
        restrictions = [random.sample(range(1000), 2) for _ in range(1000)]
        requests = [random.sample(range(1000), 2) for _ in range(1000)]
        result, seconds = timed(solve, 1000, restrictions, requests)
        self.assertEqual(result, brute(1000, restrictions, requests))
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
