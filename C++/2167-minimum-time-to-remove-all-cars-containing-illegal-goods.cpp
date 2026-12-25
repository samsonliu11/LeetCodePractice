// Time: O(n)
// Space: O(1)
// Topic: Dynamic Programming, String
class Solution {
public:
    int minimumTime(string s) {
        const int n = s.size();
        // cleared: cheapest way to clean s[0..i], by single removals or by dropping the prefix.
        int cleared = 0, best = n;
        for (int i = 0; i < n; ++i) {
            if (s[i] == '1') cleared = min(cleared + 2, i + 1);
            // Everything after i is taken off from the right end.
            best = min(best, cleared + n - 1 - i);
        }
        return best;
    }
};
