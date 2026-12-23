// Time: O(L) per operation for length L
// Space: O(total inserted length)
// Topic: Radix Tree, String
class Trie {
public:
    Trie() {}

    void insert(string word) {
        Node* node = &root_;
        size_t matched = 0;
        while (matched < word.size()) {
            unique_ptr<Node>& slot = node->children[word[matched]];
            if (!slot) {
                slot = make_unique<Node>();
                slot->label = word.substr(matched);
                slot->terminal = true;
                return;
            }
            const size_t shared = commonPrefix(slot->label, word, matched);
            if (shared < slot->label.size()) split(slot, shared);
            matched += shared;
            node = slot.get();
        }
        node->terminal = true;
    }

    bool search(string word) {
        const auto [node, complete] = locate(word);
        return node && complete && node->terminal;
    }

    bool startsWith(string prefix) { return locate(prefix).first != nullptr; }

private:
    // Edge labels keep single-child chains compact for long words.
    struct Node {
        string label;
        bool terminal = false;
        map<char, unique_ptr<Node>> children;
    };

    static size_t commonPrefix(const string& label, const string& word, size_t offset) {
        const size_t limit = min(label.size(), word.size() - offset);
        size_t length = 0;
        while (length < limit && label[length] == word[offset + length]) ++length;
        return length;
    }

    static void split(unique_ptr<Node>& slot, size_t length) {
        auto upper = make_unique<Node>();
        upper->label = slot->label.substr(0, length);
        slot->label = slot->label.substr(length);
        const char branch = slot->label.front();
        upper->children[branch] = std::move(slot);
        slot = std::move(upper);
    }

    // Returns the node reached and whether the text ends exactly at its boundary.
    pair<const Node*, bool> locate(const string& text) const {
        const Node* node = &root_;
        size_t matched = 0;
        while (matched < text.size()) {
            const auto child = node->children.find(text[matched]);
            if (child == node->children.end()) return {nullptr, false};
            node = child->second.get();
            const size_t shared = commonPrefix(node->label, text, matched);
            matched += shared;
            if (shared < node->label.size()) {
                if (matched < text.size()) return {nullptr, false};
                return {node, false};
            }
        }
        return {node, true};
    }

    Node root_;
};
