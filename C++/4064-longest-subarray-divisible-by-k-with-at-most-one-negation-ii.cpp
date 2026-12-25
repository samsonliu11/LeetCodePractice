// Time: O(n * k)
// Space: O(n + k)
// Topic: Prefix Sum, Hash Table, Number Theory
class Solution {
public:
    int longestSubarray(vector<int>& nums, int k) {
        const int n = nums.size();
        vector<int> prefix(n + 1);
        for (int i = 0; i < n; ++i) prefix[i + 1] = ((prefix[i] + nums[i]) % k + k) % k;
        // earliest[i]: first prefix whose residue is -i, stored for two periods.
        vector<int> earliest(2 * k, n + 1);
        for (int i = n; i >= 0; --i) earliest[(k - prefix[i]) % k] = i;
        copy_n(earliest.begin(), k, earliest.begin() + k);
        // latest[t]: position after the last x with 2x = t; a start must lie before it.
        vector<int> latest(k);
        int best = 0;
        for (int end = 1; end <= n; ++end) {
            latest[((2 * nums[end - 1]) % k + k) % k] = end;
            if (end <= best) continue;
            // Residues prefix[end] - t for all t are one stretch of the doubled array.
            const int* starts = earliest.data() + k - prefix[end];
            int first = min(end, starts[0]);
            for (int t = 0; t < k; ++t) first = min(first, starts[t] < latest[t] ? starts[t] : end);
            best = max(best, end - first);
        }
        return best;
    }
};
