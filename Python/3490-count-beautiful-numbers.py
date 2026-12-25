# Time: O(b * d * p) for d digits in base b and p distinct (sum, product) pairs
# Space: O(d * p)
# Topic: Digit DP, Counting, Hash Table
from collections import Counter


class Solution:
    def beautifulNumbers(self, l: int, r: int) -> int:
        # tables[p]: zero-free strings of p digits by digit sum and product.
        tables = [Counter({(0, 1): 1})]
        for _ in range(len(str(r)) - 1):
            grown = Counter()
            for (total, product), count in tables[-1].items():
                for d in range(1, 10):
                    grown[total + d, product * d] += count
            tables.append(grown)

        def completions(total, product, places):
            # A zero makes the product 0, which every sum divides.
            fits = sum(count for (s, p), count in tables[places].items() if product * p % (total + s) == 0)
            return 10**places - 9**places + fits

        def up_to(x):
            digits = list(map(int, str(x)))
            found = 0
            for size in range(1, len(digits)):
                found += sum(completions(d, d, size - 1) for d in range(1, 10))
            total, product = 0, 1
            for i, digit in enumerate(digits):
                places = len(digits) - 1 - i
                for d in range(0 if i else 1, digit):
                    found += completions(total + d, product * d, places) if product * d else 10**places
                total += digit
                product *= digit
            return found + (x > 0 and product % total == 0)

        return up_to(r) - up_to(l - 1)
