import unittest

from helpers import load_solution, rng

module = load_solution("0899-orderly-queue.py")
solve = module.Solution().orderlyQueue


class OrderlyQueueTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('cba', 1), 'acb')
        self.assertEqual(solve('baaca', 3), 'aaabc')

    def test_random(self):
        random = rng()
        for _ in range(400):
            s = "".join(random.choices("abcd", k=random.randint(1, 6)))
            k = random.randint(1, len(s))
            seen, stack = {s}, [s]
            while stack:
                t = stack.pop()
                for i in range(k):
                    other = t[:i] + t[i + 1:] + t[i]
                    if other not in seen:
                        seen.add(other)
                        stack.append(other)
            self.assertEqual(solve(s, k), min(seen))


if __name__ == "__main__":
    unittest.main()
