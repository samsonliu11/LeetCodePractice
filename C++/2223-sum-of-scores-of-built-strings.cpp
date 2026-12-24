// Time: O(n)
// Space: O(n)
// Topic: String, Z-Function
class Solution {
public:
    long long sumScores(string s) {
        const int n = s.size();
        // match[i] is the common prefix length of s and its suffix starting at i.
        vector<int> match(n);
        long long total = n;
        for (int i = 1, left = 0, right = 0; i < n; ++i) {
            if (i < right) match[i] = min(right - i, match[i - left]);
            while (i + match[i] < n && s[match[i]] == s[i + match[i]]) ++match[i];
            if (i + match[i] > right) {
                left = i;
                right = i + match[i];
            }
            total += match[i];
        }
        return total;
    }
};
