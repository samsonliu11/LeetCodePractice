// Time: O(n)
// Space: O(1)
// Topic: Dynamic Programming, Counting, String
class Solution {
public:
    int numberOfUniqueGoodSubsequences(string binary) {
        constexpr int kMod = 1'000'000'007;
        // Distinct subsequences that begin with 1, by last digit.
        long long zeros = 0, ones = 0;
        for (const char c : binary) {
            // Appending c to each of them yields every such string ending in c; "1" also starts one.
            if (c == '0') zeros = (zeros + ones) % kMod;
            else ones = (zeros + ones + 1) % kMod;
        }
        const bool zero = binary.find('0') != string::npos;
        return static_cast<int>((zeros + ones + zero) % kMod);
    }
};
