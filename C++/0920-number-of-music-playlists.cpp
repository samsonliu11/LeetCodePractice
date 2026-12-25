// Time: O(n * goal)
// Space: O(n)
// Topic: Dynamic Programming, Counting
class Solution {
public:
    int numMusicPlaylists(int n, int goal, int k) {
        constexpr long long mod = 1000000007;
        // ways[j]: playlists of the current length that use exactly j different songs.
        vector<long long> ways(n + 1);
        ways[0] = 1;
        for (int length = 1; length <= goal; ++length) {
            for (int j = min(length, n); j > 0; --j) {
                // Either a new song, or an old one outside the last k, which are all different.
                ways[j] = (ways[j - 1] * (n - j + 1) + ways[j] * max(j - k, 0)) % mod;
            }
            ways[0] = 0;
        }
        return static_cast<int>(ways[n]);
    }
};
