// Time: O(n * v) for v = 5001 values
// Space: O(v)
// Topic: Dynamic Programming, Prefix Sum, Counting
class Solution {
public:
    int countArrays(vector<int>& digitSum) {
        constexpr int kMod = 1'000'000'007, kTop = 5000;
        vector<int> digits(kTop + 1);
        for (int x = 1; x <= kTop; ++x) digits[x] = digits[x / 10] + x % 10;
        // upTo[x]: arrays so far whose last value is at most x.
        vector<int> upTo(kTop + 1, 1);
        for (const int wanted : digitSum) {
            int sum = 0;
            for (int x = 0; x <= kTop; ++x) {
                if (digits[x] == wanted) sum = (sum + upTo[x]) % kMod;
                upTo[x] = sum;
            }
        }
        return upTo[kTop];
    }
};
