// Time: O(n log n)
// Space: O(1) beyond sorting
// Topic: Sorting, Math, Combinatorics
class Solution {
public:
    int sumOfPower(vector<int>& nums) {
        constexpr long long kMod = 1'000'000'007;
        sort(nums.begin(), nums.end());
        // minima: sum of the minimum over all groups of the numbers before x, joined by x.
        long long minima = 0, total = 0;
        for (const long long x : nums) {
            total = (total + x * x % kMod * ((minima + x) % kMod)) % kMod;
            minima = (2 * minima + x) % kMod;
        }
        return static_cast<int>(total);
    }
};
