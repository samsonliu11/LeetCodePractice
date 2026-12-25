# Time: O(m^3 + n * l * w) for m distinct strings, l distinct lengths and n = |source|
# Space: O(m^2 + n)
# Topic: Shortest Path, Dynamic Programming, Hash Table, String
class Solution:
    def minimumCost(self, source: str, target: str, original: list[str], changed: list[str], cost: list[int]) -> int:
        far = float("inf")
        distance = {}
        for a, b, price in zip(original, changed, cost):
            row = distance.setdefault(a, {a: 0})
            distance.setdefault(b, {b: 0})
            row[b] = min(row.get(b, far), price)
        # Floyd-Warshall on sparse rows: only strings of equal length are ever linked.
        for middle, onward in distance.items():
            for row in distance.values():
                if middle not in row:
                    continue
                base = row[middle]
                for end, price in onward.items():
                    if base + price < row.get(end, far):
                        row[end] = base + price
        n, lengths = len(source), sorted({len(word) for word in distance})
        best = [0] + [far] * n
        for i in range(n):
            here = best[i]
            if here == far:
                continue
            if source[i] == target[i]:
                best[i + 1] = min(best[i + 1], here)
            for length in lengths:
                if i + length > n:
                    break
                row = distance.get(source[i:i + length])
                if row:
                    price = here + row.get(target[i:i + length], far)
                    if price < best[i + length]:
                        best[i + length] = price
        return best[n] if best[n] < far else -1
