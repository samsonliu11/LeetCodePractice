import unittest

from helpers import load_solution, rng

module = load_solution("1622-fancy-sequence.py")


class FancySequenceTest(unittest.TestCase):
    def test_examples(self):
        obj = module.Fancy()
        obj.append(2)
        obj.addAll(3)
        obj.append(7)
        obj.multAll(2)
        self.assertEqual(obj.getIndex(0), 10)
        obj.addAll(3)
        obj.append(10)
        obj.multAll(2)
        self.assertEqual(obj.getIndex(0), 26)
        self.assertEqual(obj.getIndex(1), 34)
        self.assertEqual(obj.getIndex(2), 20)

    def test_random(self):
        random = rng()
        for _ in range(200):
            obj, values = module.Fancy(), []
            for _ in range(60):
                kind, x = random.randrange(4), random.randint(1, 100)
                if kind == 0:
                    obj.append(x)
                    values.append(x)
                elif kind == 1:
                    obj.addAll(x)
                    values = [v + x for v in values]
                elif kind == 2:
                    obj.multAll(x)
                    values = [v * x for v in values]
                index = random.randrange(20)
                expected = values[index] % (10**9 + 7) if index < len(values) else -1
                self.assertEqual(obj.getIndex(index), expected)


if __name__ == "__main__":
    unittest.main()
