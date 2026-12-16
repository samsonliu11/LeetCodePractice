# Time: O(n)
# Space: O(log n)
# Topic: Number Theory


class Solution:
    def primePalindrome(self, n: int) -> int:
        def is_prime(x: int) -> bool:
            if x < 2:
                return False
            if x % 2 == 0:
                return x == 2
            d = 3
            while d * d <= x:
                if x % d == 0:
                    return False
                d += 2
            return True

        for small in (2, 3, 5, 7, 11):
            if small >= n:
                return small
        # Even-length palindromes are multiples of 11, so only odd lengths can be prime here.
        root = 1
        while True:
            text = str(root)
            candidate = int(text + text[-2::-1])
            if candidate >= n and is_prime(candidate):
                return candidate
            root += 1
