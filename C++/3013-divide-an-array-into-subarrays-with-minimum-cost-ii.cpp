// Time: O(n log d) for window size d = dist + 1
// Space: O(d)
// Topic: Sliding Window, Ordered Set, Heap (Priority Queue)
class Solution {
public:
    long long minimumCost(vector<int>& nums, int k, int dist) {
        const int n = nums.size();
        const size_t wanted = k - 1;
        // chosen: the k - 1 smallest entries of the window; sum is their total.
        set<pair<int, int>> chosen, rest;
        long long sum = 0, best = LLONG_MAX;
        for (int i = 1; i < n; ++i) {
            chosen.emplace(nums[i], i);
            sum += nums[i];
            const int gone = i - dist - 1;
            if (gone > 0 && !rest.erase({nums[gone], gone})) {
                chosen.erase({nums[gone], gone});
                sum -= nums[gone];
            }
            if (chosen.size() > wanted) {
                const auto largest = prev(chosen.end());
                sum -= largest->first;
                rest.insert(*largest);
                chosen.erase(largest);
            }
            // The one that left may have to be replaced, or a smaller value is waiting outside.
            if (chosen.size() < wanted && !rest.empty()) {
                sum += rest.begin()->first;
                chosen.insert(*rest.begin());
                rest.erase(rest.begin());
            }
            if (!rest.empty() && *rest.begin() < *chosen.rbegin()) {
                const auto in = *rest.begin(), out = *chosen.rbegin();
                sum += in.first - out.first;
                rest.erase(in);
                chosen.erase(out);
                chosen.insert(in);
                rest.insert(out);
            }
            if (chosen.size() == wanted) best = min(best, sum);
        }
        return nums[0] + best;
    }
};
