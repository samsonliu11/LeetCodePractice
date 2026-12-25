import unittest

from helpers import load_solution, rng

module = load_solution("0761-special-binary-string.py")
solve = module.Solution().makeLargestSpecial


def special(s):
    balance = 0
    for bit in s:
        balance += 1 if bit == "1" else -1
        if balance < 0:
            return False
    return balance == 0


def brute(s):
    seen, stack = {s}, [s]
    while stack:
        now = stack.pop()
        for i in range(len(now)):
            for j in range(i + 2, len(now), 2):
                if special(now[i:j]):
                    for k in range(j + 2, len(now) + 1, 2):
                        if special(now[j:k]):
                            swapped = now[:i] + now[j:k] + now[i:j] + now[k:]
                            if swapped not in seen:
                                seen.add(swapped)
                                stack.append(swapped)
    return max(seen)


def random_special(random, pairs):
    s, opened, balance = "", 0, 0
    while len(s) < 2 * pairs:
        if opened < pairs and (balance == 0 or random.random() < 0.5):
            s, opened, balance = s + "1", opened + 1, balance + 1
        else:
            s, balance = s + "0", balance - 1
    return s


class SpecialBinaryStringTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('11011000'), '11100100')
        self.assertEqual(solve('10'), '10')

    def test_random(self):
        random = rng()
        for _ in range(200):
            s = random_special(random, random.randint(1, 7))
            self.assertEqual(solve(s), brute(s), s)

    def test_deep(self):
        s = "1" * 25 + "0" * 25
        self.assertEqual(solve(s), s)
        self.assertEqual(solve("10" * 12 + "1100" + "10" * 11), "1100" + "10" * 23)


if __name__ == "__main__":
    unittest.main()
