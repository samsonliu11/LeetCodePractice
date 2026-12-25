// Time: O(n log^2 n)
// Space: O(n)
// Topic: Divide and Conquer, Monotonic Stack, Binary Search, Sorting
class Solution {
public:
    int shadowPairs(vector<int>& nums) {
        vector<int> order(nums.size());
        iota(order.begin(), order.end(), 0);
        return count(nums, order, 0, nums.size());
    }

private:
    // Counts pairs within [low, high) and leaves order sorted by value, equal values from right to left.
    static int count(const vector<int>& nums, vector<int>& order, int low, int high) {
        if (high - low < 2) return 0;
        const int middle = (low + high) / 2;
        int pairs = count(nums, order, low, middle) + count(nums, order, middle, high);
        vector<int> starts, ends;
        for (int i = low, j = middle; j < high; ++j) {
            const int end = order[j];
            // Left elements leave once a larger one, still below the current value, follows them.
            for (; i < middle && nums[order[i]] < nums[end]; ++i) {
                while (!starts.empty() && starts.back() < order[i]) starts.pop_back();
                starts.push_back(order[i]);
            }
            // The largest smaller value between the middle and this end bounds the start from below.
            while (!ends.empty() && ends.back() > end) ends.pop_back();
            auto first = starts.begin();
            if (!ends.empty()) {
                first = lower_bound(starts.begin(), starts.end(), nums[ends.back()],
                                    [&](int index, int value) { return nums[index] < value; });
            }
            pairs += starts.end() - first;
            ends.push_back(end);
        }
        inplace_merge(order.begin() + low, order.begin() + middle, order.begin() + high, [&](int a, int b) {
            return nums[a] != nums[b] ? nums[a] < nums[b] : a > b;
        });
        return pairs;
    }
};
