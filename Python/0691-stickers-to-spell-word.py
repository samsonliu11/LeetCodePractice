# Time: O(S * n * L) for S reachable remainders, at most 2^L, of target length L
# Space: O(S * L)
# Topic: Breadth-First Search, Hash Table, String
from collections import Counter


class Solution:
    def minStickers(self, stickers: list[str], target: str) -> int:
        counts = [Counter(sticker) for sticker in stickers]
        # Search over sorted multisets of letters that are still missing.
        start = "".join(sorted(target))
        seen = {start}
        layer = [start]
        used = 0
        while layer:
            used += 1
            following = []
            for missing in layer:
                letters = Counter(missing)
                for count in counts:
                    # Some sticker must supply the first missing letter, so choose it now.
                    if missing[0] not in count:
                        continue
                    rest = "".join(letter * (need - count[letter]) for letter, need in letters.items())
                    if not rest:
                        return used
                    if rest not in seen:
                        seen.add(rest)
                        following.append(rest)
            layer = following
        return -1
