// Time: O(n log n + s) for s swaps
// Space: O(n)
// Topic: Union Find, Greedy, Sorting
class Solution {
public:
    long long maxAlternatingSum(vector<int>& nums, vector<vector<int>>& swaps) {
        const int n = nums.size();
        vector<int> parent(n);
        iota(parent.begin(), parent.end(), 0);
        const auto find = [&](int x) {
            while (parent[x] != x) x = parent[x] = parent[parent[x]];
            return x;
        };
        for (const auto& pair : swaps) parent[find(pair[0])] = find(pair[1]);
        // Even places left per component; the largest numbers take them.
        vector<int> evens(n), order(n);
        for (int i = 0; i < n; i += 2) ++evens[find(i)];
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) { return nums[a] > nums[b]; });
        long long total = 0;
        for (const int i : order) total += evens[find(i)]-- > 0 ? nums[i] : -nums[i];
        return total;
    }
};
