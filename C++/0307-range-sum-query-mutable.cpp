// Time: O(n) construction, O(log n) per update/sumRange
// Space: O(n)
// Topic: Fenwick Tree
class NumArray {
public:
    NumArray(vector<int>& nums) : values_(nums), tree_(nums.size() + 1, 0) {
        for (size_t i = 1; i < tree_.size(); ++i) {
            tree_[i] += nums[i - 1];
            const size_t parent = i + (i & -i);
            if (parent < tree_.size()) tree_[parent] += tree_[i];
        }
    }

    void update(int index, int val) {
        const int delta = val - values_[index];
        values_[index] = val;
        for (size_t i = index + 1; i < tree_.size(); i += i & -i) tree_[i] += delta;
    }

    int sumRange(int left, int right) { return prefix(right + 1) - prefix(left); }

private:
    int prefix(size_t length) const {
        int sum = 0;
        for (size_t i = length; i > 0; i &= i - 1) sum += tree_[i];
        return sum;
    }

    vector<int> values_;
    vector<int> tree_;
};
