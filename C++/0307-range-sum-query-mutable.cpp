// Time: O(n) build, O(log n) per update and query
// Space: O(n)
// Topic: Fenwick Tree

class NumArray {
public:
    NumArray(vector<int>& nums) : values_(nums), tree_(nums.size() + 1, 0) {
        const int n = nums.size();
        // Linear build: push each node's partial sum to its Fenwick parent once.
        for (int i = 1; i <= n; ++i) {
            tree_[i] += nums[i - 1];
            const int parent = i + (i & -i);
            if (parent <= n) tree_[parent] += tree_[i];
        }
    }

    void update(int index, int val) {
        const int delta = val - values_[index];
        values_[index] = val;
        for (int i = index + 1; i < static_cast<int>(tree_.size()); i += i & -i) tree_[i] += delta;
    }

    int sumRange(int left, int right) {
        return prefix(right + 1) - prefix(left);
    }

private:
    vector<int> values_;
    vector<int> tree_;

    int prefix(int count) const {
        int sum = 0;
        for (int i = count; i > 0; i -= i & -i) sum += tree_[i];
        return sum;
    }
};
