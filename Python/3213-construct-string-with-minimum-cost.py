# Time: O(n * sqrt(c)) for n = |target| and total word length c
# Space: O(n + c)
# Topic: Dynamic Programming, Hash Table, String, Trie
class Solution:
    def minimumCost(self, target: str, words: list[str], costs: list[int]) -> int:
        n, far = len(target), float("inf")
        # child maps (node, letter) to a node of the word trie; price holds the cheapest word there.
        child, price = {}, [far]
        depth = [0]
        for word, cost in zip(words, costs):
            node = 0
            for c in word.encode():
                key = node << 7 | c
                node = child.get(key)
                if node is None:
                    node = child[key] = len(price)
                    price.append(far)
                    depth.append(0)
            price[node] = min(price[node], cost)
            depth[node] = len(word)
        # Breadth-first order is needed for failure links, so sort the edges by level.
        fail = [0] * len(price)
        # words_at: words that end at a node, longest first, as nested (length, cost, rest).
        words_at = [None] * len(price)
        level = [0]
        edges = {}
        for key, node in child.items():
            edges.setdefault(key >> 7, []).append((key & 127, node))
        for parent in level:
            for c, node in edges.get(parent, ()):
                level.append(node)
                link = fail[parent]
                while link and link << 7 | c not in child:
                    link = fail[link]
                if parent:
                    link = child.get(link << 7 | c, 0)
                fail[node] = link
                rest = words_at[link]
                words_at[node] = (depth[node], price[node], rest) if price[node] < far else rest
        best, node = [0] + [far] * n, 0
        for i, c in enumerate(target.encode(), 1):
            while node and node << 7 | c not in child:
                node = fail[node]
            node = child.get(node << 7 | c, 0)
            match, least = words_at[node], far
            while match:
                size, cost, match = match
                total = best[i - size] + cost
                if total < least:
                    least = total
            best[i] = least
        return best[n] if best[n] < far else -1
