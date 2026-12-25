// Time: O(log^2 k)
// Space: O(1)
// Topic: Math, Binary Search
class Solution {
public:
    int preimageSizeFZF(int k) {
        const auto zeroes = [](long long x) {
            long long count = 0;
            while (x > 0) count += x /= 5;
            return count;
        };
        // Zeroes only change at multiples of 5: find the first multiple with at least k of them.
        long long low = 0, high = k;
        while (low < high) {
            const long long middle = (low + high) / 2;
            if (zeroes(5 * middle) >= k) high = middle;
            else low = middle + 1;
        }
        // Then five consecutive numbers share the count, unless a multiple of 25 skipped k.
        return zeroes(5 * low) == k ? 5 : 0;
    }
};
