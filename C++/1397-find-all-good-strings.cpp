// Time: O(n * m) for evil length m
// Space: O(m)
// Topic: Dynamic Programming, KMP, String
class Solution {
public:
    int findGoodStrings(int n, string s1, string s2, string evil) {
        constexpr long long mod = 1000000007;
        const int m = evil.size();
        // advance[k][c]: matched prefix of evil after k matched letters and then c.
        vector<array<int, 26>> advance(m);
        for (int k = 0, fallback = 0; k < m; ++k) {
            const int letter = evil[k] - 'a';
            if (k > 0) advance[k] = advance[fallback];
            advance[k][letter] = k + 1;
            if (k > 0) fallback = advance[fallback][letter];
        }

        // Prefixes glued to s1 (bit 0) and/or s2 (bit 1); all others may continue freely.
        vector<array<long long, 4>> ways(m);
        ways[0][3] = 1;
        for (int i = 0; i < n; ++i) {
            vector<array<long long, 4>> next(m);
            for (int k = 0; k < m; ++k) {
                for (int glued = 0; glued < 4; ++glued) {
                    if (ways[k][glued] == 0) continue;
                    const int low = glued & 1 ? s1[i] - 'a' : 0;
                    const int high = glued & 2 ? s2[i] - 'a' : 25;
                    for (int c = low; c <= high; ++c) {
                        const int to = advance[k][c];
                        if (to == m) continue;
                        const int still = (c == low ? glued & 1 : 0) | (c == high ? glued & 2 : 0);
                        next[to][still] = (next[to][still] + ways[k][glued]) % mod;
                    }
                }
            }
            ways.swap(next);
        }
        long long total = 0;
        for (const auto& row : ways) total += accumulate(row.begin(), row.end(), 0LL);
        return static_cast<int>(total % mod);
    }
};
