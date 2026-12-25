// Time: O(n)
// Space: O(1)
// Topic: Dynamic Programming, Math
class Solution {
public:
    int numOfWays(int n) {
        constexpr long long mod = 1'000'000'007;
        // Rows with two colors (like RYR) and with three colors (like RYG).
        long long two = 6, three = 6;
        for (int row = 1; row < n; ++row) {
            // Below RYR fit three rows with two colors and two with three; below RYG two of each.
            const long long next_two = (3 * two + 2 * three) % mod;
            three = 2 * (two + three) % mod;
            two = next_two;
        }
        return static_cast<int>((two + three) % mod);
    }
};
