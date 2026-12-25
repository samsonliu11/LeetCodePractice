// Time: O(l) for the number of digits l
// Space: O(1)
// Topic: Dynamic Programming, Digit DP, String
class Solution {
public:
    int countSteppingNumbers(string low, string high) {
        const auto [below, include] = count(low);
        const auto [upto, unused] = count(high);
        return static_cast<int>((upto - below + include + kMod) % kMod);
    }

private:
    static constexpr long long kMod = 1'000'000'007;

    // Stepping numbers up to x, and whether x is one itself.
    static pair<long long, bool> count(const string& x) {
        // smaller[d]: stepping prefixes ending in d that are below the same prefix of x.
        array<long long, 10> smaller{};
        bool tight = true;
        for (size_t i = 0; i < x.size(); ++i) {
            array<long long, 10> next{};
            const int digit = x[i] - '0';
            for (int d = 0; d < 10; ++d) {
                if (d > 0) next[d] += smaller[d - 1];
                if (d < 9) next[d] += smaller[d + 1];
                // Shorter numbers start here; the first digit must stay below that of x.
                if (d > 0 && (i > 0 || d < digit)) ++next[d];
                if (i > 0 && tight && d < digit && abs(d - (x[i - 1] - '0')) == 1) ++next[d];
                next[d] %= kMod;
            }
            tight = tight && (i == 0 || abs(x[i] - x[i - 1]) == 1);
            smaller = next;
        }
        return {(accumulate(smaller.begin(), smaller.end(), 0LL) + tight) % kMod, tight};
    }
};
