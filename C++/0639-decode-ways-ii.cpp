// Time: O(n)
// Space: O(1)
// Topic: Dynamic Programming, String
class Solution {
public:
    int numDecodings(string s) {
        constexpr long long mod = 1000000007;
        // Ways to decode the text read so far, split by what its last symbol can still begin:
        // any symbol, the digit 1, or the digit 2.
        long long all = 1, one = 0, two = 0;
        for (char symbol : s) {
            long long next, next_one = 0, next_two = 0;
            if (symbol == '*') {
                next = 9 * all + 9 * one + 6 * two;
                next_one = next_two = all;
            } else {
                next = (symbol != '0' ? all : 0) + one + (symbol <= '6' ? two : 0);
                if (symbol == '1') next_one = all;
                if (symbol == '2') next_two = all;
            }
            all = next % mod;
            one = next_one;
            two = next_two;
        }
        return static_cast<int>(all);
    }
};
