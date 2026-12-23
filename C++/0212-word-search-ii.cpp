// Time: O(W + m * n * 3^L) for total word length W and longest word L
// Space: O(W)
// Topic: Trie, Backtracking
class Solution {
public:
    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        vector<Node> trie(1);
        for (int id = 0; id < static_cast<int>(words.size()); ++id) {
            int node = 0;
            for (char c : words[id]) {
                if (trie[node].next[c - 'a'] == 0) {
                    trie[node].next[c - 'a'] = static_cast<int>(trie.size());
                    ++trie[node].children;
                    trie.emplace_back();
                }
                node = trie[node].next[c - 'a'];
            }
            trie[node].word = id;
        }

        vector<string> found;
        for (int row = 0; row < static_cast<int>(board.size()); ++row) {
            for (int col = 0; col < static_cast<int>(board[0].size()); ++col) {
                explore(board, row, col, 0, trie, words, found);
            }
        }
        return found;
    }

private:
    struct Node {
        array<int, 26> next{};
        int children = 0;
        int word = -1;
    };

    static void explore(vector<vector<char>>& board, int row, int col, int parent, vector<Node>& trie,
                        const vector<string>& words, vector<string>& found) {
        if (row < 0 || row >= static_cast<int>(board.size()) || col < 0 ||
            col >= static_cast<int>(board[0].size()) || board[row][col] == kVisited) {
            return;
        }
        const char letter = board[row][col];
        const int node = trie[parent].next[letter - 'a'];
        if (node == 0) return;
        if (trie[node].word >= 0) {
            found.push_back(words[trie[node].word]);
            trie[node].word = -1;
        }

        board[row][col] = kVisited;
        explore(board, row + 1, col, node, trie, words, found);
        explore(board, row - 1, col, node, trie, words, found);
        explore(board, row, col + 1, node, trie, words, found);
        explore(board, row, col - 1, node, trie, words, found);
        board[row][col] = letter;

        // Detaching exhausted leaves stops later searches from revisiting found words.
        if (trie[node].children == 0 && trie[node].word < 0) {
            trie[parent].next[letter - 'a'] = 0;
            --trie[parent].children;
        }
    }

    static constexpr char kVisited = '#';
};
