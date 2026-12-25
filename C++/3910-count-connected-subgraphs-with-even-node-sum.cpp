// Time: O(2^n * n)
// Space: O(2^n)
// Topic: Bitmask, Graph, Enumeration
class Solution {
public:
    int evenSumSubgraphs(vector<int>& nums, vector<vector<int>>& edges) {
        const int n = nums.size();
        vector<int> adjacent(n);
        for (const auto& edge : edges) {
            adjacent[edge[0]] |= 1 << edge[1];
            adjacent[edge[1]] |= 1 << edge[0];
        }
        vector<char> connected(1 << n), odd(1 << n);
        int total = 0;
        for (int mask = 1; mask < 1 << n; ++mask) {
            connected[mask] = !(mask & (mask - 1));
            for (int v = 0; v < n; ++v) {
                if (!(mask >> v & 1)) continue;
                const int rest = mask ^ (1 << v);
                odd[mask] = odd[rest] ^ nums[v];
                // Some vertex of a connected set can be removed without splitting it.
                connected[mask] |= connected[rest] && (adjacent[v] & rest);
            }
            total += connected[mask] && !odd[mask];
        }
        return total;
    }
};
