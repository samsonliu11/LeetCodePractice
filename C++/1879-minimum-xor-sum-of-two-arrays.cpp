// Time: O(n^3)
// Space: O(n^2)
// Topic: Graph, Minimum-Cost Matching
class Solution {
public:
    int minimumXORSum(vector<int>& nums1, vector<int>& nums2) {
        const int n = nums1.size();
        // Hungarian algorithm; index 0 is a virtual column that starts each augmentation.
        vector<int> rowPotential(n + 1), colPotential(n + 1), matchedRow(n + 1), previous(n + 1);
        for (int row = 1; row <= n; ++row) {
            vector<int> slack(n + 1, INT_MAX);
            vector<char> visited(n + 1);
            int col = 0;
            matchedRow[0] = row;
            do {
                visited[col] = true;
                const int current = matchedRow[col];
                int delta = INT_MAX, nearest = 0;
                for (int c = 1; c <= n; ++c) {
                    if (visited[c]) continue;
                    const int reduced = (nums1[current - 1] ^ nums2[c - 1]) - rowPotential[current] - colPotential[c];
                    if (reduced < slack[c]) {
                        slack[c] = reduced;
                        previous[c] = col;
                    }
                    if (slack[c] < delta) {
                        delta = slack[c];
                        nearest = c;
                    }
                }
                // Shifting potentials keeps reduced costs non-negative and exposes a tight edge.
                for (int c = 0; c <= n; ++c) {
                    if (visited[c]) {
                        rowPotential[matchedRow[c]] += delta;
                        colPotential[c] -= delta;
                    } else if (c > 0) {
                        slack[c] -= delta;
                    }
                }
                col = nearest;
            } while (matchedRow[col] != 0);
            for (; col != 0; col = previous[col]) matchedRow[col] = matchedRow[previous[col]];
        }
        return -colPotential[0];
    }
};
