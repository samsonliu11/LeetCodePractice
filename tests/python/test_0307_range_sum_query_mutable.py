import unittest

from helpers import load_solution, rng, timed

NumArray = load_solution("0307-range-sum-query-mutable.py").NumArray


class TestNumArray(unittest.TestCase):
    def test_example(self):
        obj = NumArray([1, 3, 5])
        self.assertEqual(obj.sumRange(0, 2), 9)
        obj.update(1, 2)
        self.assertEqual(obj.sumRange(0, 2), 8)

    def test_edge_cases(self):
        obj = NumArray([-100])
        self.assertEqual(obj.sumRange(0, 0), -100)
        obj.update(0, 100)
        self.assertEqual(obj.sumRange(0, 0), 100)

        obj = NumArray([0, 0, 0, 0, 0])
        obj.update(4, 7)
        obj.update(0, -3)
        self.assertEqual(obj.sumRange(0, 4), 4)
        self.assertEqual(obj.sumRange(4, 4), 7)
        self.assertEqual(obj.sumRange(1, 3), 0)

    def test_input_not_aliased(self):
        nums = [1, 2, 3]
        obj = NumArray(nums)
        obj.update(0, 10)
        self.assertEqual(nums, [1, 2, 3])
        self.assertEqual(obj.sumRange(0, 2), 15)

    def test_random_against_list(self):
        r = rng(307)
        for _ in range(500):
            n = r.randint(1, 40)
            values = [r.randint(-100, 100) for _ in range(n)]
            obj = NumArray(list(values))
            for _ in range(60):
                if r.random() < 0.4:
                    index, val = r.randrange(n), r.randint(-100, 100)
                    obj.update(index, val)
                    values[index] = val
                else:
                    left = r.randrange(n)
                    right = r.randrange(left, n)
                    self.assertEqual(obj.sumRange(left, right), sum(values[left:right + 1]))

    def test_max_constraints(self):
        r = rng(1)
        n = 3 * 10**4
        values = [r.randint(-100, 100) for _ in range(n)]
        ops = [(r.random() < 0.5, r.randrange(n), r.randrange(n), r.randint(-100, 100)) for _ in range(n)]

        def workload():
            obj = NumArray(values)
            total = 0
            for is_update, a, b, val in ops:
                if is_update:
                    obj.update(a, val)
                else:
                    total += obj.sumRange(min(a, b), max(a, b))
            return obj.sumRange(0, n - 1), total

        (full, _), seconds = timed(workload)
        expected = list(values)
        for is_update, a, _, val in ops:
            if is_update:
                expected[a] = val
        self.assertEqual(full, sum(expected))
        self.assertLess(seconds, 5.0)


if __name__ == "__main__":
    unittest.main()
