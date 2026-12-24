// Time: O(n^2) worst case, all comparisons exact
// Space: O(1)
// Topic: Greedy, String
class Solution {
public:
    int longestDecomposition(string text) {
        const string_view view(text);
        int chunks = 0;
        size_t left = 0, right = view.size(), length = 1;
        // The shortest matching prefix and suffix can always be cut off without losing chunks.
        while (left + 2 * length <= right) {
            if (view.substr(left, length) == view.substr(right - length, length)) {
                chunks += 2;
                left += length;
                right -= length;
                length = 1;
            } else {
                ++length;
            }
        }
        return chunks + (left < right);
    }
};
