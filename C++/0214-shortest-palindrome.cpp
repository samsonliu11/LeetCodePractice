// Time: O(n)
// Space: O(n)
// Topic: Advanced String Algorithms

class Solution {
public:
    string shortestPalindrome(string s) {
        const string rev(s.rbegin(), s.rend());
        // The longest palindromic prefix is the longest border of s + '#' + reverse(s).
        const string t = s + "#" + rev;
        vector<int> fail(t.size(), 0);
        for (size_t i = 1; i < t.size(); ++i) {
            int j = fail[i - 1];
            while (j > 0 && t[i] != t[j]) j = fail[j - 1];
            if (t[i] == t[j]) ++j;
            fail[i] = j;
        }
        const int keep = fail.back();
        return rev.substr(0, s.size() - keep) + s;
    }
};
