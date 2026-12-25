// Time: O(n * 4^m)
// Space: O(3 * 2^m)
// Topic: Dynamic Programming, Matrix, Combinatorics
class Solution {
public:
    int colorTheGrid(int m, int n) {
        constexpr int kMod = 1'000'000'007;
        // Columns without equal neighbors, as strings of colors.
        vector<string> columns{""};
        for (int i = 0; i < m; ++i) {
            vector<string> longer;
            for (const auto& column : columns) {
                for (const char color : {'r', 'g', 'b'}) {
                    if (column.empty() || column.back() != color) longer.push_back(column + color);
                }
            }
            columns.swap(longer);
        }
        const int size = columns.size();
        vector<vector<int>> fits(size);
        for (int a = 0; a < size; ++a) {
            for (int b = 0; b < size; ++b) {
                bool clash = false;
                for (int i = 0; i < m; ++i) clash |= columns[a][i] == columns[b][i];
                if (!clash) fits[a].push_back(b);
            }
        }
        vector<int> ways(size, 1);
        for (int step = 1; step < n; ++step) {
            vector<int> next(size);
            for (int a = 0; a < size; ++a) {
                long long total = 0;
                for (const int b : fits[a]) total += ways[b];
                next[a] = total % kMod;
            }
            ways.swap(next);
        }
        return static_cast<int>(accumulate(ways.begin(), ways.end(), 0LL) % kMod);
    }
};
