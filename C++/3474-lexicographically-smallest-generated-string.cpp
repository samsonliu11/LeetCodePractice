// Time: O(n * m)
// Space: O(n + m)
// Topic: Greedy, String, String Matching
class Solution {
public:
    string generateString(string str1, string str2) {
        const int n = str1.size(), m = str2.size();
        string word(n + m - 1, '?');
        for (int i = 0; i < n; ++i) {
            for (int j = 0; str1[i] == 'T' && j < m; ++j) {
                if (word[i + j] != '?' && word[i + j] != str2[j]) return "";
                word[i + j] = str2[j];
            }
        }
        vector<char> free(word.size());
        for (size_t i = 0; i < word.size(); ++i) {
            if (word[i] != '?') continue;
            free[i] = 1;
            word[i] = 'a';
        }
        for (int i = 0; i < n; ++i) {
            if (str1[i] == 'T' || word.compare(i, m, str2)) continue;
            // Break the match as far right as possible to stay smallest.
            int j = i + m - 1;
            while (j >= i && !free[j]) --j;
            if (j < i) return "";
            word[j] = 'b';
            free[j] = 0;
        }
        return word;
    }
};
