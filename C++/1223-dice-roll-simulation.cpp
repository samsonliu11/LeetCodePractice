// Time: O(n)
// Space: O(n)
// Topic: Dynamic Programming, Counting
class Solution {
public:
    int dieSimulator(int n, vector<int>& rollMax) {
        constexpr long long kMod = 1'000'000'007;
        // ending[i][f]: valid sequences of length i that end with face f.
        vector<array<long long, 6>> ending(n + 1);
        vector<long long> total(n + 1);
        ending[0].fill(0);
        total[0] = 1;
        for (int i = 1; i <= n; ++i) {
            for (int f = 0; f < 6; ++f) {
                ending[i][f] = total[i - 1];
                // Drop sequences whose last run just became one too long.
                const int before = i - rollMax[f] - 1;
                if (before >= 0) ending[i][f] += kMod - (total[before] - ending[before][f] + kMod) % kMod;
                ending[i][f] %= kMod;
                total[i] += ending[i][f];
            }
            total[i] %= kMod;
        }
        return static_cast<int>(total[n]);
    }
};
