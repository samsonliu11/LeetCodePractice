// Time: O(w * m + m * t) for w words of length m and target length t
// Space: O(m * 26 + t)
// Topic: Dynamic Programming, Counting
class Solution {
public:
    int numWays(vector<string>& words, string target) {
        constexpr int mod = 1000000007;
        const int columns = words[0].size(), length = target.size();
        vector<array<int, 26>> count(columns);
        for (const string& word : words) {
            for (int k = 0; k < columns; ++k) ++count[k][word[k] - 'a'];
        }
        // ways[j]: ways to form the first j letters from the columns seen so far.
        vector<int> ways(length + 1);
        ways[0] = 1;
        for (int k = 0; k < columns; ++k) {
            // Descending j uses each column at most once.
            for (int j = min(length, k + 1); j > 0; --j) {
                const long long cells = count[k][target[j - 1] - 'a'];
                ways[j] = static_cast<int>((ways[j] + cells * ways[j - 1]) % mod);
            }
        }
        return ways[length];
    }
};
