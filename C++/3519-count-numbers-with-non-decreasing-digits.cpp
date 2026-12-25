// Time: O(d^2 + b * d') for d decimal digits and d' digits in base b
// Space: O(b * d')
// Topic: Digit DP, Combinatorics, Math
class Solution {
public:
    int countNumbers(string l, string r, int b) {
        const auto [below, own] = count(l, b);
        const auto [upto, last] = count(r, b);
        return static_cast<int>((upto + last - below + kMod) % kMod);
    }

private:
    static constexpr long long kMod = 1'000'000'007;

    // Valid numbers from 0 up to but excluding x, and whether x is valid itself.
    static pair<long long, int> count(string x, int b) {
        vector<int> digits;
        while (!x.empty()) {
            // Divide the decimal string by b.
            string quotient;
            int rest = 0;
            for (const char c : x) {
                rest = 10 * rest + c - '0';
                if (!quotient.empty() || rest >= b) quotient += static_cast<char>('0' + rest / b);
                rest %= b;
            }
            digits.push_back(rest);
            x = quotient;
        }
        // rising[m]: non-decreasing strings of the current length over m digits.
        const int n = digits.size();
        vector<long long> rising(b + 1, 1);
        vector<vector<long long>> table;
        for (int i = 0; i < n; ++i) {
            table.push_back(rising);
            rising[0] = 0;
            for (int m = 1; m <= b; ++m) rising[m] = (rising[m] + rising[m - 1]) % kMod;
        }
        long long total = 0;
        for (int i = n - 1, last = 0; i >= 0; last = digits[i--]) {
            if (digits[i] < last) return {total, 0};
            // A smaller digit d here leaves i places for digits from d on.
            for (int d = last; d < digits[i]; ++d) total = (total + table[i][b - d]) % kMod;
        }
        return {total, 1};
    }
};
