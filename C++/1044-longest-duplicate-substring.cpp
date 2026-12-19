// Time: O(n log^2 n)
// Space: O(n)
// Topic: Advanced String Algorithms

class Solution {
public:
    string longestDupSubstring(string s) {
        const int n = s.size();
        vector<int> sa(n), rank(n), tmp(n);
        for (int i = 0; i < n; ++i) {
            sa[i] = i;
            rank[i] = s[i];
        }
        // Prefix doubling: sort by (rank of first k chars, rank of next k chars).
        for (int k = 1;; k <<= 1) {
            auto key = [&](int i) { return make_pair(rank[i], i + k < n ? rank[i + k] : -1); };
            sort(sa.begin(), sa.end(), [&](int a, int b) { return key(a) < key(b); });
            tmp[sa[0]] = 0;
            for (int i = 1; i < n; ++i) tmp[sa[i]] = tmp[sa[i - 1]] + (key(sa[i - 1]) < key(sa[i]));
            rank = tmp;
            if (rank[sa[n - 1]] == n - 1) break;
        }
        // Kasai: the LCP with the previous suffix drops by at most one per step.
        int bestLen = 0, bestPos = 0;
        for (int i = 0, h = 0; i < n; ++i) {
            if (rank[i] == 0) {
                h = 0;
                continue;
            }
            const int j = sa[rank[i] - 1];
            while (i + h < n && j + h < n && s[i + h] == s[j + h]) ++h;
            if (h > bestLen) {
                bestLen = h;
                bestPos = i;
            }
            if (h > 0) --h;
        }
        return s.substr(bestPos, bestLen);
    }
};
