// Time: O(n log v) for values up to v
// Space: O(n + v)
// Topic: Dynamic Programming, Fenwick Tree
class Solution {
public:
    long long maxAlternatingSum(vector<int>& nums, int k) {
        const int n = nums.size(), limit = *max_element(nums.begin(), nums.end()) + 1;
        // afterFall[v]: best sums whose last step went down (or a single element), by last value.
        vector<long long> afterFall(limit + 1), afterRise(limit + 1), rise(n), fall(n);
        const auto best = [&](const vector<long long>& tree, int below) {
            long long result = 0;
            for (int i = below; i > 0; i &= i - 1) result = max(result, tree[i]);
            return result;
        };
        const auto put = [&](vector<long long>& tree, int at, long long sum) {
            for (int i = at; i <= limit; i += i & -i) tree[i] = max(tree[i], sum);
        };
        long long answer = 0;
        for (int i = 0; i < n; ++i) {
            if (i >= k) {
                const int value = nums[i - k];
                put(afterFall, value, fall[i - k]);
                // Mirrored values turn "larger than" into a prefix query.
                put(afterRise, limit - value, rise[i - k]);
            }
            rise[i] = nums[i] + best(afterFall, nums[i] - 1);
            fall[i] = nums[i] + best(afterRise, limit - nums[i] - 1);
            answer = max({answer, rise[i], fall[i]});
        }
        return answer;
    }
};
