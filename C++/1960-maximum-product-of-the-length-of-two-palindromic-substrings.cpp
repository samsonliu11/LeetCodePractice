// Time: O(n)
// Space: O(n)
// Topic: String, Palindrome, Dynamic Programming
class Solution {
public:
    long long maxProduct(string s) {
        const int n = s.size();
        // left[i]: longest odd palindrome ending exactly at i, then within s[0..i].
        // right[i]: likewise starting at i, then within s[i..].
        vector<int> radius(n), left(n, 1), right(n, 1);
        for (int i = 0, centre = 0, reach = 0; i < n; ++i) {
            int r = i < reach ? min(reach - i, radius[2 * centre - i]) : 0;
            while (i - r > 0 && i + r + 1 < n && s[i - r - 1] == s[i + r + 1]) ++r;
            radius[i] = r;
            left[i + r] = max(left[i + r], 2 * r + 1);
            right[i - r] = max(right[i - r], 2 * r + 1);
            if (i + r > reach) centre = i, reach = i + r;
        }
        // Dropping both ends of a palindrome leaves a palindrome one step inside.
        for (int i = n - 2; i >= 0; --i) left[i] = max(left[i], left[i + 1] - 2);
        for (int i = 1; i < n; ++i) right[i] = max(right[i], right[i - 1] - 2);
        for (int i = 1; i < n; ++i) left[i] = max(left[i], left[i - 1]);
        for (int i = n - 2; i >= 0; --i) right[i] = max(right[i], right[i + 1]);
        long long best = 0;
        for (int i = 1; i < n; ++i) best = max(best, static_cast<long long>(left[i - 1]) * right[i]);
        return best;
    }
};
