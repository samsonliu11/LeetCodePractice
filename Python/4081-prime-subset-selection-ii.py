# Time: O(p * s) for p primes up to n
# Space: O(p * s)
# Topic: Dynamic Programming, Knapsack, Number Theory, Greedy
class Solution:
    def maxPrimeSubset(self, n: int, s: int) -> list[int]:
        primes = [p for p in range(2, n + 1) if all(p % d for d in range(2, int(p**0.5) + 1))]
        far = float("inf")
        # fewest[i][t]: least number of primes from index i on with sum t.
        fewest = [[0] + [far] * s]
        for p in reversed(primes):
            last = fewest[-1]
            fewest.append([min(a, b + 1) for a, b in zip(last, [far] * p + last)])
        fewest.reverse()
        rest = max(t for t in range(s + 1) if fewest[0][t] < far)
        chosen = []
        for p, now, later in zip(primes, fewest, fewest[1:]):
            # Taking the smaller prime first whenever possible is lexicographically best.
            if p <= rest and now[rest] == later[rest - p] + 1:
                chosen.append(p)
                rest -= p
        return chosen
