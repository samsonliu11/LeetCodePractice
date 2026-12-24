// Time: O(n log n + k log k)
// Space: O(k) auxiliary; reorders the input in place
// Topic: Heap, Sorting
class Solution {
public:
    long long kSum(vector<int>& nums, int k) {
        long long largest = 0;
        for (int& num : nums) {
            largest += max(num, 0);
            num = abs(num);
        }
        // Every subset sum equals the largest one minus some subset sum of the absolute values.
        sort(nums.begin(), nums.end());
        long long loss = 0;
        // (loss, i): a subset whose largest chosen element is nums[i].
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> heap;
        heap.emplace(nums[0], 0);
        while (--k > 0) {
            const auto [sum, i] = heap.top();
            heap.pop();
            loss = sum;
            if (i + 1 == static_cast<int>(nums.size())) continue;
            // Extending or replacing the last element generates every subset exactly once.
            heap.emplace(sum + nums[i + 1], i + 1);
            heap.emplace(sum + nums[i + 1] - nums[i], i + 1);
        }
        return largest - loss;
    }
};
