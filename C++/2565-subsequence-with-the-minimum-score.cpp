// Time: O(n + m)
// Space: O(m)
// Topic: Two Pointers, Greedy, String
class Solution {
public:
    int minimumScore(string s, string t) {
        const int n = s.size(), m = t.size();
        // latest[j]: largest start in s from which t[j..] is still a subsequence, or -1.
        vector<int> latest(m + 1, -1);
        latest[m] = n;
        for (int i = n - 1, j = m; i >= 0 && j > 0; --i) {
            if (s[i] == t[j - 1]) latest[--j] = i;
        }
        // used: characters of s consumed by the greedy match of the kept prefix t[0..left).
        int best = m, right = 0;
        for (int left = 0, used = 0; left <= m; ++left) {
            right = max(right, left);
            while (latest[right] < used) ++right;
            best = min(best, right - left);
            if (left == m) break;
            while (used < n && s[used] != t[left]) ++used;
            if (used++ == n) break;
        }
        return best;
    }
};
