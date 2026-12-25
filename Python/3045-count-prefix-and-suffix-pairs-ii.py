# Time: O(s) expected for s total letters
# Space: O(s)
# Topic: Trie, String
from typing import List


class Solution:
    def countPrefixSuffixPairs(self, words: List[str]) -> int:
        # Each edge fixes the next letter from the front and from the back at once, so a
        # word ending at a node on the path is both a prefix and a suffix.
        trie, ending = {}, [0]
        pairs = 0
        for word in words:
            node = 0
            for letters in zip(word, reversed(word)):
                key = node, letters
                node = trie.get(key)
                if node is None:
                    node = trie[key] = len(ending)
                    ending.append(0)
                pairs += ending[node]
            ending[node] += 1
        return pairs
