// Time: O(|a| + |b|)
// Space: O(|b|)
// Topic: Advanced String Algorithms

class Solution {
public:
    int repeatedStringMatch(string a, string b) {
        const int n = a.size(), m = b.size();
        vector<int> fail(m, 0);
        for (int i = 1, k = 0; i < m; ++i) {
            while (k && b[i] != b[k]) k = fail[k - 1];
            if (b[i] == b[k]) ++k;
            fail[i] = k;
        }
        // Any match must start inside the first copy of a, so n + m characters of a^inf suffice.
        for (int i = 0, k = 0; i < n + m; ++i) {
            const char c = a[i % n];
            while (k && c != b[k]) k = fail[k - 1];
            if (c == b[k]) ++k;
            if (k == m) return i / n + 1;
        }
        return -1;
    }
};
