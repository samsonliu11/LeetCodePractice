// Time: O(n * x)
// Space: O(x)
// Topic: Combinatorics, Dynamic Programming, Math
class Solution {
public:
    int numberOfWays(int n, int x, int y) {
        constexpr long long kMod = 1'000'000'007;
        // ways[b]: assignments so far that use exactly b stages.
        vector<long long> ways(x + 1);
        ways[0] = 1;
        for (int i = 0; i < n; ++i) {
            // The next performer joins a used stage or opens one of the empty ones.
            for (int b = x; b > 0; --b) ways[b] = (ways[b] * b + ways[b - 1] * (x - b + 1)) % kMod;
            ways[0] = 0;
        }
        long long total = 0, scores = 1;
        for (int b = 1; b <= x; ++b) {
            scores = scores * y % kMod;
            total = (total + ways[b] * scores) % kMod;
        }
        return static_cast<int>(total);
    }
};
