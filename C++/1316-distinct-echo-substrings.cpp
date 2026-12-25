// Time: O(n^2)
// Space: O(n^2)
// Topic: String, Dynamic Programming
class Solution {
public:
    int distinctEchoSubstrings(string text) {
        const int n = text.size();
        // common[i][j]: length of the common prefix of the suffixes at i < j; at most 2000.
        vector<vector<short>> common(n + 1, vector<short>(n + 1));
        for (int i = n - 1; i >= 0; --i) {
            for (int j = n - 1; j > i; --j) {
                if (text[i] == text[j]) common[i][j] = static_cast<short>(common[i + 1][j + 1] + 1);
            }
        }
        int echoes = 0;
        for (int start = 0; start < n; ++start) {
            int repeated = 0;
            for (int i = 0; i < start; ++i) repeated = max<int>(repeated, common[i][start]);
            // The next `repeated` letters occurred earlier already; only longer echoes are new.
            for (int half = repeated / 2 + 1; start + 2 * half <= n; ++half) {
                echoes += common[start][start + half] >= half;
            }
        }
        return echoes;
    }
};
