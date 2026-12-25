# Time: O(a^2 * n) for the ten digits a
# Space: O(a^2)
# Topic: Dynamic Programming, Counting, String
class Solution:
    def countPalindromes(self, s: str) -> int:
        digits = [int(c) for c in s]
        # before[y][x]: pairs x..y to the left; after[y][x]: pairs y..x to the right.
        before, after = [[0] * 10 for _ in range(10)], [[0] * 10 for _ in range(10)]
        seen, ahead = [0] * 10, [0] * 10
        for d in reversed(digits):
            after[d] = [pairs + x for pairs, x in zip(after[d], ahead)]
            ahead[d] += 1
        # matched[y]: sum of before[y][x] * after[y][x], refreshed when row y changes.
        matched, total = [0] * 10, 0
        for d in digits:
            ahead[d] -= 1
            after[d] = [pairs - x for pairs, x in zip(after[d], ahead)]
            matched[d] = sum(map(int.__mul__, before[d], after[d]))
            total += sum(matched)
            before[d] = [pairs + x for pairs, x in zip(before[d], seen)]
            seen[d] += 1
            matched[d] = sum(map(int.__mul__, before[d], after[d]))
        return total % (10**9 + 7)
