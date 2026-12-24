// Time: O(min(m, n) * log(m * n))
// Space: O(1)
// Topic: Binary Search, Math
class Solution {
public:
    int findKthNumber(int m, int n, int k) {
        if (m > n) swap(m, n);
        int low = 1, high = m * n;
        while (low < high) {
            const int middle = low + (high - low) / 2;
            int notLarger = 0;
            for (int row = 1; row <= m; ++row) notLarger += min(n, middle / row);
            if (notLarger >= k) {
                high = middle;
            } else {
                low = middle + 1;
            }
        }
        // The smallest value with rank at least k necessarily appears in the table.
        return low;
    }
};
