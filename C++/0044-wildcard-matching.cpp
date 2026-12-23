// Time: O(m * n)
// Space: O(1)
// Topic: Greedy, String
class Solution {
public:
    bool isMatch(string s, string p) {
        size_t text = 0, pattern = 0;
        size_t star = string::npos, resume = 0;
        while (text < s.size()) {
            if (pattern < p.size() && p[pattern] == '*') {
                star = pattern++;
                resume = text;
            } else if (pattern < p.size() && (p[pattern] == '?' || p[pattern] == s[text])) {
                ++text;
                ++pattern;
            } else if (star != string::npos) {
                // Only the latest star needs to absorb more characters.
                pattern = star + 1;
                text = ++resume;
            } else {
                return false;
            }
        }
        return p.find_first_not_of('*', pattern) == string::npos;
    }
};
