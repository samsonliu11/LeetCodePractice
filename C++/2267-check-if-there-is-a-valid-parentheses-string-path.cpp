// Time: O(m * n * (m + n) / w) for word size w
// Space: O(n * (m + n) / w)
// Topic: Dynamic Programming, Bitset, Matrix
class Solution {
public:
    bool hasValidPath(vector<vector<char>>& grid) {
        const int n = grid[0].size();
        // Bit b of open[c]: some path to column c of this row has b unclosed brackets.
        using Balances = bitset<200>;
        vector<Balances> open(n);
        for (size_t r = 0; r < grid.size(); ++r) {
            for (int c = 0; c < n; ++c) {
                Balances before = open[c];
                if (c > 0) before |= open[c - 1];
                if (r == 0 && c == 0) before.set(0);
                // Closing with nothing open shifts the path out, as required.
                open[c] = grid[r][c] == '(' ? before << 1 : before >> 1;
            }
        }
        return open.back()[0];
    }
};
