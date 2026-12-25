// Time: O(n + m) for m pairs
// Space: O(n + m)
// Topic: Arrays, Prefix Sum, Greedy, Enumeration
class Solution {
public:
    long long maxSubarrays(int n, vector<vector<int>>& conflictingPairs) {
        vector<vector<int>> ends(n + 1);
        for (const auto& pair : conflictingPairs) {
            ends[min(pair[0], pair[1])].push_back(max(pair[0], pair[1]));
        }
        // gain[e]: extra subarrays once the pair that ends at e and limits them is gone.
        vector<long long> gain(n + 2);
        long long total = 0, best = 0;
        int first = n + 1, second = n + 1;
        for (int start = n; start > 0; --start) {
            for (const int end : ends[start]) {
                second = min(second, max(first, end));
                first = min(first, end);
            }
            total += first - start;
            gain[first] += second - first;
            best = max(best, gain[first]);
        }
        return total + best;
    }
};
