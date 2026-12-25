# Time: O(1) per operation
# Space: O(n)
# Topic: Design, Math, Number Theory
MOD = 1_000_000_007
INVERSE = [0] + [pow(m, MOD - 2, MOD) for m in range(1, 101)]


class Fancy:
    def __init__(self):
        # The current value of a stored x is scale * x + shift; unscale inverts scale.
        self.stored = []
        self.scale = self.unscale = 1
        self.shift = 0

    def append(self, val: int) -> None:
        self.stored.append((val - self.shift) * self.unscale % MOD)

    def addAll(self, inc: int) -> None:
        self.shift = (self.shift + inc) % MOD

    def multAll(self, m: int) -> None:
        self.scale = self.scale * m % MOD
        self.unscale = self.unscale * INVERSE[m] % MOD
        self.shift = self.shift * m % MOD

    def getIndex(self, idx: int) -> int:
        if idx >= len(self.stored):
            return -1
        return (self.stored[idx] * self.scale + self.shift) % MOD
