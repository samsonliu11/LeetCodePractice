// Time: O(n + m)
// Space: O(1)
// Topic: Sliding Window, Counting, String
class Solution {
public:
    long long validSubstringCount(string word1, string word2) {
        array<int, 26> need{};
        for (const char c : word2) ++need[c - 'a'];
        int missing = word2.size(), left = 0;
        long long total = 0;
        for (const char c : word1) {
            missing -= need[c - 'a']-- > 0;
            // Shrink just past validity: every start before left works for this end.
            while (missing == 0) missing += ++need[word1[left++] - 'a'] > 0;
            total += left;
        }
        return total;
    }
};
