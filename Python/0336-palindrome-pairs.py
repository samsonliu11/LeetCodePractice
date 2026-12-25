# Time: O(s) expected for s total characters
# Space: O(s)
# Topic: String, Trie, KMP
class Solution:
    def palindromePairs(self, words: list[str]) -> list[list[int]]:
        def shorter_first(words: list[str]) -> list[list[int]]:
            """Pairs (i, j), len(words[i]) <= len(words[j]), whose concatenation is a palindrome."""
            trie, owner = {}, {}
            for i, word in enumerate(words):
                node = 0
                for letter in word:
                    node = trie.setdefault((node, letter), len(trie) + 1)
                owner[node] = i

            pairs = []
            for j, word in enumerate(words):
                # words[j] must read X + reversed(words[i]) with X a palindrome.
                node, rest, matches = 0, len(word), []
                while node is not None:
                    if owner.get(node, j) != j:
                        matches.append((rest, owner[node]))
                    rest -= 1
                    node = trie.get((node, word[rest])) if rest >= 0 else None
                if matches:
                    palindromes = palindromic_prefixes(word)
                    pairs += [[i, j] for length, i in matches if length in palindromes]
            return pairs

        def palindromic_prefixes(word: str) -> set[int]:
            # They are exactly the borders of word + '#' + reversed(word).
            text = word + "#" + word[::-1]
            border = [0] * len(text)
            size = 0
            for i in range(1, len(text)):
                while size and text[i] != text[size]:
                    size = border[size - 1]
                size += text[i] == text[size]
                border[i] = size
            lengths = {0}
            while size:
                lengths.add(size)
                size = border[size - 1]
            return lengths

        # Reversing every word swaps the roles, which covers pairs with a longer first word.
        mirrored = shorter_first([word[::-1] for word in words])
        return shorter_first(words) + [[i, j] for j, i in mirrored if len(words[i]) > len(words[j])]
