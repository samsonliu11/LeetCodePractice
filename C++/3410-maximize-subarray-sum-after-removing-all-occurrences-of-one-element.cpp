// Time: O(n) expected
// Space: O(n)
// Topic: Dynamic Programming, Prefix Sum, Hash Table
class Solution {
public:
    long long maxSubarraySum(vector<int>& nums) {
        const int largest = *max_element(nums.begin(), nums.end());
        if (largest < 0) return largest;
        // start: least prefix sum; removed[x]: the same if every x behind it is dropped.
        unordered_map<int, long long> removed;
        long long sum = 0, start = 0, lowest = 0, best = 0;
        for (const int x : nums) {
            sum += x;
            if (x < 0) {
                auto& value = removed.try_emplace(x, start).first->second;
                value = min(value, start) + x;
                lowest = min(lowest, value);
            }
            best = max(best, sum - lowest);
            start = min(start, sum);
            lowest = min(lowest, sum);
        }
        return best;
    }
};
