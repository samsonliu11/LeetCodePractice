// Time: O(n + v log v) for values up to v
// Space: O(v)
// Topic: Prefix Sum, Number Theory, Math
class Solution {
public:
    int sumOfFlooredPairs(vector<int>& nums) {
        const int top = *max_element(nums.begin(), nums.end());
        vector<int> count(top + 1), atLeast(top + 2);
        for (const int x : nums) ++count[x];
        for (int x = top; x > 0; --x) atLeast[x] = atLeast[x + 1] + count[x];
        long long total = 0;
        for (int x = 1; x <= top; ++x) {
            if (!count[x]) continue;
            // Every multiple reached adds one to the quotient.
            long long quotients = 0;
            for (int multiple = x; multiple <= top; multiple += x) quotients += atLeast[multiple];
            total = (total + quotients % 1'000'000'007 * count[x]) % 1'000'000'007;
        }
        return static_cast<int>(total);
    }
};
