// Time: O(n * c) for c carpets
// Space: O(n)
// Topic: Dynamic Programming, String
class Solution {
public:
    int minimumWhiteTiles(string floor, int numCarpets, int carpetLen) {
        const int n = floor.size();
        if (static_cast<long long>(numCarpets) * carpetLen >= n) return 0;
        // least[i]: visible white tiles among the first i with the carpets used so far.
        vector<int> least(n + 1);
        for (int i = 0; i < n; ++i) least[i + 1] = least[i] + (floor[i] == '1');
        for (int used = 0; used < numCarpets; ++used) {
            vector<int> next(n + 1);
            for (int i = 1; i <= n; ++i) {
                // Either tile i shows, or the new carpet ends on it.
                next[i] = min(next[i - 1] + (floor[i - 1] == '1'), least[max(i - carpetLen, 0)]);
            }
            least.swap(next);
        }
        return least[n];
    }
};
