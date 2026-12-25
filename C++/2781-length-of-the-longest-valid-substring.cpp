// Time: O(f * m + n * m^2) expected for f patterns of length up to m
// Space: O(f * m)
// Topic: Sliding Window, Hash Table, String
class Solution {
public:
    int longestValidSubstring(string word, vector<string>& forbidden) {
        const unordered_set<string> banned(forbidden.begin(), forbidden.end());
        int longest = 0, left = 0;
        for (int right = 0; right < static_cast<int>(word.size()); ++right) {
            // Patterns have at most 10 letters; the latest start of one ending here is binding.
            for (int start = right; start >= max(left, right - 9); --start) {
                if (banned.count(word.substr(start, right - start + 1))) {
                    left = start + 1;
                    break;
                }
            }
            longest = max(longest, right - left + 1);
        }
        return longest;
    }
};
