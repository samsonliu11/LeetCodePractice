// Time: O(c * n) for c candidate strings, at most a few times 7!
// Space: O(c)
// Topic: Breadth-First Search, Greedy, String, Enumeration
class Solution {
public:
    string longestSubsequenceRepeatedK(string s, int k) {
        string letters;
        for (char c = 'a'; c <= 'z'; ++c) {
            if (count(s.begin(), s.end(), c) >= k) letters += c;
        }
        const auto repeats = [&](const string& part) {
            size_t matched = 0;
            for (const char c : s) matched += c == part[matched % part.size()];
            return matched >= part.size() * k;
        };
        // Prefixes of valid strings are valid; layers stay in increasing order.
        vector<string> layer{""};
        while (true) {
            vector<string> next;
            for (const string& prefix : layer) {
                for (const char c : letters) {
                    if (repeats(prefix + c)) next.push_back(prefix + c);
                }
            }
            if (next.empty()) return layer.back();
            layer.swap(next);
        }
    }
};
