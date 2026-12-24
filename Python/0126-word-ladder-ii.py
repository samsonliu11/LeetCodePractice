# Time: O(n * L^2 + A * D) for n words of length L and A answers of D words
# Space: O(n * L^2) auxiliary beyond the answers
# Topic: Breadth-First Search, Backtracking
from collections import defaultdict


class Solution:
    def findLadders(self, beginWord: str, endWord: str, wordList: list[str]) -> list[list[str]]:
        words = set(wordList) | {beginWord}
        if endWord not in wordList:
            return []
        # Words that share a pattern with one blanked letter are adjacent.
        buckets = defaultdict(list)
        for word in words:
            for i in range(len(word)):
                buckets[word[:i] + "*" + word[i + 1:]].append(word)

        # Search from the end so that every step kept below makes progress toward it.
        distance = {endWord: 0}
        layer = [endWord]
        while layer and beginWord not in distance:
            following = []
            for word in layer:
                for i in range(len(word)):
                    for other in buckets[word[:i] + "*" + word[i + 1:]]:
                        if other not in distance:
                            distance[other] = distance[word] + 1
                            following.append(other)
            layer = following
        if beginWord not in distance:
            return []

        ladders = [[beginWord]]
        for remaining in range(distance[beginWord] - 1, -1, -1):
            ladders = [
                ladder + [other]
                for ladder in ladders
                for i in range(len(beginWord))
                for other in buckets[ladder[-1][:i] + "*" + ladder[-1][i + 1:]]
                if distance.get(other) == remaining
            ]
        return ladders
