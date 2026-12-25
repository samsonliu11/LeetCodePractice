// Time: O(log n) amortized per operation
// Space: O(n)
// Topic: Design, Stack, Ordered Set
class DinnerPlates {
public:
    DinnerPlates(int capacity) : capacity_(capacity) {}

    void push(int val) {
        if (open_.empty()) {
            open_.insert(static_cast<int>(stacks_.size()));
            stacks_.emplace_back();
        }
        const int index = *open_.begin();
        stacks_[index].push_back(val);
        if (static_cast<int>(stacks_[index].size()) == capacity_) open_.erase(index);
    }

    int pop() { return popAtStack(static_cast<int>(stacks_.size()) - 1); }

    int popAtStack(int index) {
        if (index < 0 || index >= static_cast<int>(stacks_.size())) return -1;
        if (stacks_[index].empty()) return -1;
        const int val = stacks_[index].back();
        stacks_[index].pop_back();
        open_.insert(index);
        // Trailing empty stacks are dropped, so the last stack is the rightmost nonempty one.
        while (!stacks_.empty() && stacks_.back().empty()) {
            stacks_.pop_back();
            open_.erase(static_cast<int>(stacks_.size()));
        }
        return val;
    }

private:
    int capacity_;
    vector<vector<int>> stacks_;
    set<int> open_;  // existing stacks with room
};
