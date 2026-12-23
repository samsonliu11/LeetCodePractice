// Time: O(L) per addWord, O(26^d * L) per search with d dots
// Space: O(total inserted length)
// Topic: Trie, Depth-First Search
class WordDictionary {
public:
    WordDictionary() : nodes_(1) {}

    void addWord(string word) {
        int node = 0;
        for (char c : word) {
            if (nodes_[node].next[c - 'a'] == 0) {
                nodes_[node].next[c - 'a'] = static_cast<int>(nodes_.size());
                nodes_.emplace_back();
            }
            node = nodes_[node].next[c - 'a'];
        }
        nodes_[node].terminal = true;
    }

    bool search(string word) { return matches(word, 0, 0); }

private:
    // Child index 0 means absent, since the root is never a child.
    struct Node {
        array<int, 26> next{};
        bool terminal = false;
    };

    bool matches(const string& word, size_t position, int node) const {
        for (; position < word.size(); ++position) {
            if (word[position] == '.') {
                for (int child : nodes_[node].next) {
                    if (child != 0 && matches(word, position + 1, child)) return true;
                }
                return false;
            }
            node = nodes_[node].next[word[position] - 'a'];
            if (node == 0) return false;
        }
        return nodes_[node].terminal;
    }

    vector<Node> nodes_;
};
