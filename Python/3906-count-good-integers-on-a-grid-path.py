# Time: O(16 * 10^2)
# Space: O(10)
# Topic: Digit DP, Dynamic Programming, Matrix
class Solution:
    def countGoodIntegersOnPath(self, l: int, r: int, directions: str) -> int:
        path, place = {0}, 0
        for direction in directions:
            place += 4 if direction == "D" else 1
            path.add(place)

        def up_to(x):
            # loose[d]: smaller prefixes whose last path digit is d; the prefix of x itself is apart.
            loose, last, valid = [0] * 10, 0, True
            for i, c in enumerate(f"{x:016}"):
                digit = int(c)
                if i in path:
                    loose = [sum(loose[:d + 1]) for d in range(10)]
                    if valid:
                        for d in range(last, digit):
                            loose[d] += 1
                        valid, last = digit >= last, digit
                else:
                    loose = [10 * ways for ways in loose]
                    if valid:
                        loose[last] += digit
            return sum(loose) + valid

        return up_to(r) - up_to(l - 1)
