// Time: O(n)
// Space: O(1)
// Topic: Greedy, Combinatorics, Counting
class Solution {
public:
    int countKSubsequencesWithMaxBeauty(string s, int k) {
        constexpr long long kMod = 1'000'000'007;
        vector<int> count(26);
        for (const char c : s) ++count[c - 'a'];
        sort(count.rbegin(), count.rend());
        if (k > 26 || count[k - 1] == 0) return 0;
        long long ways = 1;
        for (int i = 0; i < k; ++i) ways = ways * count[i] % kMod;
        // Letters as frequent as the last chosen one are interchangeable.
        const int tied = std::count(count.begin(), count.end(), count[k - 1]);
        const int chosen = std::count(count.begin(), count.begin() + k, count[k - 1]);
        long long subsets = 1;
        for (int i = 1; i <= chosen; ++i) subsets = subsets * (tied - i + 1) / i;
        return static_cast<int>(ways * (subsets % kMod) % kMod);
    }
};
