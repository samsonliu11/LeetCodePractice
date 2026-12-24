// Time: O((n + m) * log C) for the largest absolute product C
// Space: O(n + m)
// Topic: Binary Search, Two Pointers
class Solution {
public:
    long long kthSmallestProduct(vector<int>& nums1, vector<int>& nums2, long long k) {
        // Ascending magnitudes; zeros count as non-negative.
        const auto [negative1, positive1] = split(nums1);
        const auto [negative2, positive2] = split(nums2);
        const long long opposite = static_cast<long long>(negative1.size()) * positive2.size() +
                                   static_cast<long long>(positive1.size()) * negative2.size();
        // Products of opposite signs come first, ordered by descending magnitude.
        if (k <= opposite) return -kthMagnitude(negative1, positive2, positive1, negative2, opposite - k + 1);
        return kthMagnitude(negative1, negative2, positive1, positive2, k - opposite);
    }

private:
    static pair<vector<int>, vector<int>> split(const vector<int>& nums) {
        const auto zero = lower_bound(nums.begin(), nums.end(), 0);
        vector<int> negative(make_reverse_iterator(zero), nums.rend());
        for (int& value : negative) value = -value;
        return {negative, vector<int>(zero, nums.end())};
    }

    // k-th smallest among all a * b and c * d with every factor non-negative.
    static long long kthMagnitude(const vector<int>& a, const vector<int>& b, const vector<int>& c,
                                  const vector<int>& d, long long k) {
        long long low = 0, high = 10000000000;
        while (low < high) {
            const long long middle = (low + high) / 2;
            if (countUpTo(a, b, middle) + countUpTo(c, d, middle) >= k) {
                high = middle;
            } else {
                low = middle + 1;
            }
        }
        return low;
    }

    static long long countUpTo(const vector<int>& a, const vector<int>& b, long long limit) {
        long long total = 0;
        size_t fitting = b.size();
        for (int value : a) {
            while (fitting > 0 && static_cast<long long>(value) * b[fitting - 1] > limit) --fitting;
            total += fitting;
        }
        return total;
    }
};
