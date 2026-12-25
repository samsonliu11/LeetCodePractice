// Time: O(n * k)
// Space: O(1)
// Topic: Greedy, Palindrome, String
class Solution {
public:
    int maxPalindromes(string s, int k) {
        const int n = s.size();
        const auto palindrome = [&](int left, int right) {
            while (left < right && s[left] == s[right]) ++left, --right;
            return left >= right;
        };
        int chosen = 0, start = 0;
        // Longer palindromes contain one of length k or k + 1, so the earliest end is found here.
        for (int end = k - 1; end < n; ++end) {
            const int left = end - k + 1;
            if ((left >= start && palindrome(left, end)) || (left > start && palindrome(left - 1, end))) {
                ++chosen;
                start = end + 1;
            }
        }
        return chosen;
    }
};
