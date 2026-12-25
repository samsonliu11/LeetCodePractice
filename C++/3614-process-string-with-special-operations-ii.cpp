// Time: O(n)
// Space: O(n)
// Topic: Simulation, String, Math
class Solution {
public:
    char processStr(string s, long long k) {
        const int n = s.size();
        vector<long long> length(n + 1);
        for (int i = 0; i < n; ++i) {
            if (s[i] == '*') length[i + 1] = max(length[i] - 1, 0LL);
            else if (s[i] == '#') length[i + 1] = 2 * length[i];
            else length[i + 1] = length[i] + (s[i] != '%');
        }
        if (k >= length[n]) return '.';
        // Trace the position back to the step that appended it.
        for (int i = n - 1;; --i) {
            if (s[i] == '#') {
                if (k >= length[i]) k -= length[i];
            } else if (s[i] == '%') {
                k = length[i] - 1 - k;
            } else if (s[i] != '*' && k == length[i]) {
                return s[i];
            }
        }
    }
};
