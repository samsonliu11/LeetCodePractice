// Time: O(n)
// Space: O(n)
// Topic: Tree, Topological Sort, String
class Solution {
public:
    int longestPath(vector<int>& parent, string s) {
        const int n = parent.size();
        vector<int> pending(n), leaves;
        for (int node = 1; node < n; ++node) ++pending[parent[node]];
        for (int node = 0; node < n; ++node) {
            if (pending[node] == 0) leaves.push_back(node);
        }
        // down[v]: nodes on the longest valid chain that starts at v and only descends.
        vector<int> down(n, 1);
        int longest = 1;
        for (size_t i = 0; leaves[i] != 0; ++i) {
            const int node = leaves[i], up = parent[node];
            if (s[node] != s[up]) {
                // Join this chain with the best chain found so far below the same parent.
                longest = max(longest, down[up] + down[node]);
                down[up] = max(down[up], down[node] + 1);
            }
            if (--pending[up] == 0) leaves.push_back(up);
        }
        return longest;
    }
};
