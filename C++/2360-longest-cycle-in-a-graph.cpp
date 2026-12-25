// Time: O(n)
// Space: O(n)
// Topic: Graph, Simulation
class Solution {
public:
    int longestCycle(vector<int>& edges) {
        const int n = edges.size();
        // seen[v]: step at which v was first visited; later walks have larger steps.
        vector<int> seen(n);
        int longest = -1;
        for (int start = 0, step = 1; start < n; ++start) {
            const int walk_start = step;
            int node = start;
            for (; node >= 0 && seen[node] == 0; node = edges[node]) seen[node] = step++;
            // Returning to a node of this same walk closes a new cycle.
            if (node >= 0 && seen[node] >= walk_start) longest = max(longest, step - seen[node]);
        }
        return longest;
    }
};
