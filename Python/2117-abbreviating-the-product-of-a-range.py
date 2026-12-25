# Time: O(M(d)) big-integer work for a product of d digits
# Space: O(d)
# Topic: Math, Simulation, Number Theory
from math import prod


class Solution:
    def abbreviateProduct(self, left: int, right: int) -> str:
        product = prod(range(left, right + 1))
        # Trailing zeros: factors 5, limited by the factors 2.
        fives, rest = 0, product
        while rest % 5 == 0:
            rest //= 5
            fives += 1
        twos = (product & -product).bit_length() - 1
        zeros = min(fives, twos)
        product //= 10 ** zeros
        if product < 10**10:
            return f"{product}e{zeros}"
        # Estimate the length from the bits, then correct it.
        digits = int(product.bit_length() * 0.30103)
        while 10**digits <= product:
            digits += 1
        return f"{product // 10 ** (digits - 5)}...{product % 10**5:05}e{zeros}"
