// Time: O(n)
// Space: O(n)
// Topic: Greedy, Arrays, Hash Table
class Solution {
public:
    vector<int> maximumMEX(vector<int>& nums) {
        const int n = nums.size();
        // goal[i]: MEX of everything from i on, the best any piece starting there can reach.
        vector<int> goal(n), seen(n + 2, -1);
        for (int i = n - 1, mex = 0; i >= 0; --i) {
            if (nums[i] <= n) seen[nums[i]] = n;
            while (seen[mex] == n) ++mex;
            goal[i] = mex;
        }
        vector<int> result;
        for (int start = 0, end; start < n; start = end) {
            // The shortest piece with all smaller numbers leaves the most for later.
            const int wanted = goal[start];
            end = start;
            for (int missing = wanted; end == start || missing; ++end) {
                const int x = nums[end];
                if (x >= wanted || (seen[x] >= start && seen[x] < n)) continue;
                seen[x] = end;
                --missing;
            }
            result.push_back(wanted);
        }
        return result;
    }
};
