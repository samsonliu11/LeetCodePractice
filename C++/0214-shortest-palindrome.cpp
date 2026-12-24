// Time: O(n)
// Space: O(n)
// Topic: String, KMP
class Solution {
public:
    string shortestPalindrome(string s) {
        const string reversed(s.rbegin(), s.rend());
        // The longest border of s + '#' + reverse(s) is the longest palindromic prefix of s.
        const string joined = s + '#' + reversed;
        vector<int> border(joined.size());
        for (size_t i = 1; i < joined.size(); ++i) {
            int length = border[i - 1];
            while (length > 0 && joined[i] != joined[length]) length = border[length - 1];
            border[i] = length + (joined[i] == joined[length]);
        }
        return reversed.substr(0, s.size() - border.back()) + s;
    }
};
