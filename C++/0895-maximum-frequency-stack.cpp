// Time: O(1) expected amortized per push/pop
// Space: O(n)
// Topic: Hash Table, Stack
class FreqStack {
public:
    FreqStack() {}

    void push(int val) {
        const size_t frequency = ++frequency_[val];
        if (frequency > levels_.size()) levels_.emplace_back();
        levels_[frequency - 1].push_back(val);
    }

    int pop() {
        const int val = levels_.back().back();
        levels_.back().pop_back();
        if (levels_.back().empty()) levels_.pop_back();
        const auto found = frequency_.find(val);
        if (--found->second == 0) frequency_.erase(found);
        return val;
    }

private:
    unordered_map<int, int> frequency_;
    // levels_[f] holds, in push order, the values whose (f + 1)-th copy is on the stack.
    vector<vector<int>> levels_;
};
