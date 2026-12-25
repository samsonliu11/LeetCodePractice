// Time: O(n + |a| + |b|)
// Space: O(n + |a| + |b|)
// Topic: String Matching, Two Pointers, String
class Solution {
public:
    vector<int> beautifulIndices(string s, string a, string b, int k) {
        const auto first = occurrences(s, a), second = occurrences(s, b);
        vector<int> indices;
        size_t j = 0;
        for (const int i : first) {
            // Occurrences of b left of i - k are useless for all later i as well.
            while (j < second.size() && second[j] < i - k) ++j;
            if (j < second.size() && second[j] <= i + k) indices.push_back(i);
        }
        return indices;
    }

private:
    static vector<int> occurrences(const string& text, const string& pattern) {
        const int m = pattern.size();
        if (m > static_cast<int>(text.size())) return {};
        // border[i]: longest proper prefix of the pattern that is a suffix of its first i characters.
        vector<int> border(m + 1), found;
        border[0] = -1;
        for (int i = 0, j = -1; i < m; border[++i] = ++j) {
            while (j >= 0 && pattern[i] != pattern[j]) j = border[j];
        }
        for (int i = 0, j = 0; i < static_cast<int>(text.size()); ++i) {
            while (j >= 0 && (j == m || text[i] != pattern[j])) j = border[j];
            if (++j == m) found.push_back(i - m + 1);
        }
        return found;
    }
};
