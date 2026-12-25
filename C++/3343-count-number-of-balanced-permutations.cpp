// Time: O(n^2 * s) for digit sum s
// Space: O(n * s)
// Topic: Dynamic Programming, Combinatorics, Knapsack
class Solution {
public:
    int countBalancedPermutations(string num) {
        constexpr long long kMod = 1'000'000'007;
        const int n = num.size(), places = n / 2;
        const int sum = accumulate(num.begin(), num.end(), 0) - n * '0';
        if (sum % 2) return 0;
        // subsets[c][s]: ways to give c of the digits, told apart, with sum s to the odd places.
        vector<vector<int>> subsets(places + 1, vector<int>(sum / 2 + 1));
        subsets[0][0] = 1;
        for (const char c : num) {
            const int digit = c - '0';
            for (int count = places; count > 0; --count) {
                for (int s = sum / 2; s >= digit; --s) {
                    int& ways = subsets[count][s];
                    ways += subsets[count - 1][s - digit];
                    if (ways >= kMod) ways -= kMod;
                }
            }
        }
        vector<long long> factorial(n + 1, 1), inverse(n + 1, 1);
        for (int i = 1; i <= n; ++i) {
            factorial[i] = factorial[i - 1] * i % kMod;
            if (i > 1) inverse[i] = (kMod - kMod / i) * inverse[kMod % i] % kMod;
        }
        long long total = subsets[places][sum / 2] * factorial[places] % kMod * factorial[n - places] % kMod;
        // Equal digits are interchangeable after all.
        for (char digit = '0'; digit <= '9'; ++digit) {
            for (int i = count(num.begin(), num.end(), digit); i > 1; --i) total = total * inverse[i] % kMod;
        }
        return static_cast<int>(total);
    }
};
