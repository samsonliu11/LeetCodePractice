# Time: O(10!) worst case for ten letters
# Space: O(1)
# Topic: Backtracking, Math
class Solution:
    def isSolvable(self, words: list[str], result: str) -> bool:
        # The equation is linear: the sum of weight * digit over all letters must be 0.
        weight = {}
        for sign, group in (1, words), (-1, [result]):
            for word in group:
                for power, letter in enumerate(reversed(word)):
                    weight[letter] = weight.get(letter, 0) + sign * 10**power
        nonzero = {word[0] for word in (*words, result) if len(word) > 1}

        # Heavy letters first; low[i] and high[i] bound what letters i.. can still contribute.
        letters = sorted(weight, key=lambda letter: -abs(weight[letter]))
        low, high = [0], [0]
        for letter in reversed(letters):
            low.append(low[-1] + min(0, 9 * weight[letter]))
            high.append(high[-1] + max(0, 9 * weight[letter]))
        low.reverse()
        high.reverse()

        def search(i: int, total: int, used: int) -> bool:
            if not low[i] <= -total <= high[i]:
                return False
            if i == len(letters):
                return True
            letter = letters[i]
            return any(
                not used >> digit & 1
                and search(i + 1, total + digit * weight[letter], used | 1 << digit)
                for digit in range(letter in nonzero, 10)
            )

        return search(0, 0, 0)
