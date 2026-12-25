// Time: O(n) expected
// Space: O(min(n, d)) for index distance d
// Topic: Bucket Sort, Sliding Window, Hash Table
class Solution {
public:
    bool containsNearbyAlmostDuplicate(vector<int>& nums, int indexDiff, int valueDiff) {
        // Values in one bucket differ by at most valueDiff, so a window never holds two per bucket.
        const long long width = static_cast<long long>(valueDiff) + 1;
        const auto bucket_of = [&](long long value) {
            return value >= 0 ? value / width : (value + 1) / width - 1;
        };
        unordered_map<long long, long long> window;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            const long long value = nums[i], bucket = bucket_of(value);
            if (window.count(bucket)) return true;
            for (long long side : {bucket - 1, bucket + 1}) {
                const auto near = window.find(side);
                if (near != window.end() && abs(near->second - value) <= valueDiff) return true;
            }
            window[bucket] = value;
            if (i >= indexDiff) window.erase(bucket_of(nums[i - indexDiff]));
        }
        return false;
    }
};
