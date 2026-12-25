# Time: O(s * m^2) build for s words of length up to m, O(m) per query
# Space: O(s * m^2)
# Topic: Hash Table, String, Design
class WordFilter:
    def __init__(self, words: list[str]):
        # Later words overwrite earlier ones, which keeps the largest index per combination.
        self.latest = {}
        for i, word in enumerate(words):
            suffixes = [word[start:] for start in range(len(word))]
            for end in range(1, len(word) + 1):
                prefix = word[:end]
                for suffix in suffixes:
                    self.latest[prefix, suffix] = i

    def f(self, pref: str, suff: str) -> int:
        return self.latest.get((pref, suff), -1)
