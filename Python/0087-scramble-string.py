# Time: O(n^4 / w) for w-bit machine words
# Space: O(n^3 / w)
# Topic: Dynamic Programming, Bitmask, String
class Solution:
    def isScramble(self, s1: str, s2: str) -> bool:
        n = len(s1)
        # Bit j of match[length][i]: s1[i:i+length] scrambles into s2[j:j+length].
        match = [None, [sum(1 << j for j in range(n) if s2[j] == letter) for letter in s1]]
        for length in range(2, n + 1):
            row = []
            for i in range(n - length + 1):
                starts = 0
                for cut in range(1, length):
                    left, right = match[cut][i], match[length - cut][i + cut]
                    # Halves stay in place, or trade places.
                    starts |= left & right >> cut | right & left >> length - cut
                row.append(starts)
            match.append(row)
        return bool(match[n][0])
