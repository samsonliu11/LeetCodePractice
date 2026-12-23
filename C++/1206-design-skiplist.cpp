// Time: O(log n) expected per operation
// Space: O(n) expected
// Topic: Linked List, Randomized Data Structure
class Skiplist {
public:
    Skiplist() : head_(new Node(-1, kMaxLevel)) {}

    // Every node is linked at level 0, which therefore owns the structure.
    ~Skiplist() {
        while (head_) {
            Node* next = head_->next[0];
            delete head_;
            head_ = next;
        }
    }

    Skiplist(const Skiplist&) = delete;
    Skiplist& operator=(const Skiplist&) = delete;

    bool search(int target) {
        const Node* candidate = predecessors(target)[0]->next[0];
        return candidate && candidate->val == target;
    }

    void add(int num) {
        const array<Node*, kMaxLevel> before = predecessors(num);
        Node* node = new Node(num, randomLevel());
        for (size_t level = 0; level < node->next.size(); ++level) {
            node->next[level] = before[level]->next[level];
            before[level]->next[level] = node;
        }
    }

    bool erase(int num) {
        const array<Node*, kMaxLevel> before = predecessors(num);
        Node* node = before[0]->next[0];
        if (!node || node->val != num) return false;
        // The first duplicate at level 0 is also the first at each level it reaches.
        for (size_t level = 0; level < node->next.size(); ++level) {
            before[level]->next[level] = node->next[level];
        }
        delete node;
        return true;
    }

private:
    static constexpr int kMaxLevel = 16;

    struct Node {
        int val;
        vector<Node*> next;
        Node(int val, int levels) : val(val), next(levels, nullptr) {}
    };

    // Last node strictly below num on every level.
    array<Node*, kMaxLevel> predecessors(int num) const {
        array<Node*, kMaxLevel> before{};
        Node* node = head_;
        for (int level = kMaxLevel - 1; level >= 0; --level) {
            while (node->next[level] && node->next[level]->val < num) node = node->next[level];
            before[level] = node;
        }
        return before;
    }

    int randomLevel() {
        int level = 1;
        while (level < kMaxLevel && (random_() & 1u)) ++level;
        return level;
    }

    Node* head_;
    mt19937 random_;
};
