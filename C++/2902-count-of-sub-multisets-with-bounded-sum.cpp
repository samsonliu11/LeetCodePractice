// Time: O(r * sqrt(s)) for s the sum of nums
// Space: O(r)
// Topic: Dynamic Programming, Knapsack, Hash Table, Prefix Sum
class Solution {
public:
    int countSubMultisets(vector<int>& nums, int l, int r) {
        constexpr int kMod = 1'000'000'007;
        map<int, int> count;
        for (const int x : nums) ++count[x];
        vector<int> ways(r + 1);
        // Any number of zeros changes no sum.
        ways[0] = count[0] + 1;
        count.erase(0);
        for (const auto& [x, copies] : count) {
            // First allow unlimited copies, then take back the choices with too many.
            for (int sum = x; sum <= r; ++sum) ways[sum] = (ways[sum] + ways[sum - x]) % kMod;
            const long long excess = (copies + 1LL) * x;
            for (int sum = r; sum >= excess; --sum) ways[sum] = (ways[sum] - ways[sum - excess] + kMod) % kMod;
        }
        long long total = 0;
        for (int sum = l; sum <= r; ++sum) total += ways[sum];
        return static_cast<int>(total % kMod);
    }
};
