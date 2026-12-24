// Time: O(n^2)
// Space: O(n)
// Topic: String, Manacher
class Solution {
public:
    bool checkPartitioning(string s) {
        const int n = s.size();
        // reach[c] is the palindrome radius around center c, where centers run over letters and gaps.
        string padded(2 * n + 1, '|');
        for (int i = 0; i < n; ++i) padded[2 * i + 1] = s[i];
        const int size = padded.size();
        vector<int> reach(size);
        for (int center = 0, middle = 0, right = 0; center < size; ++center) {
            int& radius = reach[center];
            if (center < right) radius = min(right - center, reach[2 * middle - center]);
            while (center > radius && center + radius + 1 < size &&
                   padded[center - radius - 1] == padded[center + radius + 1]) {
                ++radius;
            }
            if (center + radius > right) {
                middle = center;
                right = center + radius;
            }
        }
        // In padded coordinates s[begin, end) is centered at begin + end.
        const auto palindrome = [&](int begin, int end) { return reach[begin + end] >= end - begin; };
        for (int first = 1; first < n - 1; ++first) {
            if (!palindrome(0, first)) continue;
            for (int second = first + 1; second < n; ++second) {
                if (palindrome(first, second) && palindrome(second, n)) return true;
            }
        }
        return false;
    }
};
