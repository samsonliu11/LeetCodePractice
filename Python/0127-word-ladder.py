# Time: O(n * L^2) for n words of length L
# Space: O(n * L^2)
# Topic: Breadth-First Search, Hash Table
from collections import defaultdict


class Solution:
    def ladderLength(self, beginWord: str, endWord: str, wordList: list[str]) -> int:
        unused = set(wordList)
        if endWord not in unused:
            return 0
        buckets = defaultdict(list)
        for word in unused:
            for i in range(len(word)):
                buckets[word[:i] + "*" + word[i + 1:]].append(word)
        near, far = {beginWord}, {endWord}
        unused -= near | far
        length = 2
        while near:
            # Expanding the smaller side keeps both search balls shallow.
            if len(near) > len(far):
                near, far = far, near
            following = set()
            for word in near:
                for i in range(len(word)):
                    # A used bucket has nothing left to offer: all its words were just visited.
                    for other in buckets.pop(word[:i] + "*" + word[i + 1:], ()):
                        if other in far:
                            return length
                        if other in unused:
                            unused.remove(other)
                            following.add(other)
            near = following
            length += 1
        return 0
