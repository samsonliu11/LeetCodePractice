// Time: O(n)
// Space: O(n)
// Topic: Advanced String Algorithms

// '#' separators unify odd and even centers; '^' and '$' stop expansion without bounds checks.
class Solution {
public:
    string longestPalindrome(string s) {
        string t = "^";
        for (char c : s) {
            t += '#';
            t += c;
        }
        t += "#$";

        const int n = t.size();
        vector<int> radius(n, 0);
        int center = 0, right = 0;
        for (int i = 1; i < n - 1; ++i) {
            if (i < right) {
                radius[i] = min(right - i, radius[2 * center - i]);
            }
            while (t[i + radius[i] + 1] == t[i - radius[i] - 1]) {
                ++radius[i];
            }
            if (i + radius[i] > right) {
                center = i;
                right = i + radius[i];
            }
        }

        int best = 1;
        for (int i = 2; i < n - 1; ++i) {
            if (radius[i] > radius[best]) {
                best = i;
            }
        }
        return s.substr((best - radius[best]) / 2, radius[best]);
    }
};
