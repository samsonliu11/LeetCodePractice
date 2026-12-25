// Time: O(n + k^2)
// Space: O(n + k)
// Topic: Dynamic Programming, Prefix Sum, Combinatorics, String
class Solution {
public:
    int possibleStringCount(string word, int k) {
        constexpr long long kMod = 1'000'000'007;
        vector<int> runs;
        for (size_t i = 0; i < word.size(); ++i) {
            if (i && word[i] == word[i - 1]) ++runs.back();
            else runs.push_back(1);
        }
        long long total = 1;
        for (const int run : runs) total = total * run % kMod;
        // Each run keeps at least one letter.
        const int extra = k - static_cast<int>(runs.size());
        if (extra <= 0) return static_cast<int>(total);
        // ways[j]: choices with j letters beyond the first of each run, for j < extra.
        vector<long long> ways(extra), sums(extra + 1);
        ways[0] = 1;
        for (const int run : runs) {
            if (run == 1) continue;
            for (int j = 0; j < extra; ++j) sums[j + 1] = (sums[j] + ways[j]) % kMod;
            for (int j = 0; j < extra; ++j) ways[j] = (sums[j + 1] - sums[max(0, j - run + 1)] + kMod) % kMod;
        }
        for (const long long count : ways) total += kMod - count;
        return static_cast<int>(total % kMod);
    }
};
