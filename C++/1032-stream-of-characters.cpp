// Time: O(s) build for s total letters, O(1) per query
// Space: O(s)
// Topic: Trie, Aho-Corasick, Design
class StreamChecker {
public:
    StreamChecker(vector<string>& words) : next_(1), accepts_(1) {
        for (const string& word : words) {
            int node = 0;
            for (char letter : word) {
                if (next_[node][letter - 'a'] == 0) {
                    const int child = static_cast<int>(next_.size());
                    next_[node][letter - 'a'] = child;
                    next_.emplace_back();
                    accepts_.push_back(false);
                }
                node = next_[node][letter - 'a'];
            }
            accepts_[node] = true;
        }

        // Missing edges are redirected along suffix links, turning the trie into an automaton.
        vector<int> link(next_.size()), order;
        for (int child : next_[0]) {
            if (child) order.push_back(child);
        }
        for (size_t head = 0; head < order.size(); ++head) {
            const int node = order[head], fallback = link[node];
            if (accepts_[fallback]) accepts_[node] = true;
            for (int letter = 0; letter < 26; ++letter) {
                int& child = next_[node][letter];
                if (child) {
                    link[child] = next_[fallback][letter];
                    order.push_back(child);
                } else {
                    child = next_[fallback][letter];
                }
            }
        }
    }

    bool query(char letter) {
        state_ = next_[state_][letter - 'a'];
        return accepts_[state_];
    }

private:
    vector<array<int, 26>> next_;
    vector<bool> accepts_;  // some word is a suffix of the state's string
    int state_ = 0;
};
