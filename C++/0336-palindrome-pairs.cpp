// Time: O(n * k^2)
// Space: O(n * k)
// Topic: Advanced String Algorithms

class Solution {
public:
    vector<vector<int>> palindromePairs(vector<string>& words) {
        unordered_map<string, int> index;
        for (int i = 0; i < (int)words.size(); ++i) index[string(words[i].rbegin(), words[i].rend())] = i;
        vector<vector<int>> out;
        for (int i = 0; i < (int)words.size(); ++i) {
            const string& w = words[i];
            const int len = w.size();
            for (int cut = 0; cut <= len; ++cut) {
                // w = A + P with P a palindrome pairs with reverse(A) placed after w.
                if (isPal(w, cut, len)) {
                    auto it = index.find(w.substr(0, cut));
                    if (it != index.end() && it->second != i) out.push_back({i, it->second});
                }
                // w = P + B with P a nonempty palindrome pairs with reverse(B) placed before w.
                if (cut > 0 && isPal(w, 0, cut)) {
                    auto it = index.find(w.substr(cut));
                    if (it != index.end() && it->second != i) out.push_back({it->second, i});
                }
            }
        }
        return out;
    }

private:
    static bool isPal(const string& s, int lo, int hi) {
        for (--hi; lo < hi; ++lo, --hi)
            if (s[lo] != s[hi]) return false;
        return true;
    }
};
