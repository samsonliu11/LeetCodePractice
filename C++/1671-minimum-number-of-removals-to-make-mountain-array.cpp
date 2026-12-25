// Time: O(n log n)
// Space: O(n)
// Topic: Dynamic Programming, Binary Search
class Solution {
public:
    int minimumMountainRemovals(vector<int>& nums) {
        const int n = nums.size();
        const auto rising = rising_lengths(nums.begin(), nums.end());
        const auto falling = rising_lengths(nums.rbegin(), nums.rend());
        int longest = 0;
        for (int peak = 0; peak < n; ++peak) {
            const int left = rising[peak], right = falling[n - 1 - peak];
            // A peak needs at least one element on either side.
            if (left > 1 && right > 1) longest = max(longest, left + right - 1);
        }
        return n - longest;
    }

private:
    // Length of the longest strictly increasing subsequence that ends at each element.
    template <typename Iterator>
    static vector<int> rising_lengths(Iterator begin, Iterator end) {
        vector<int> lengths, tails;
        for (; begin != end; ++begin) {
            const auto it = lower_bound(tails.begin(), tails.end(), *begin);
            lengths.push_back(it - tails.begin() + 1);
            if (it == tails.end()) {
                tails.push_back(*begin);
            } else {
                *it = *begin;
            }
        }
        return lengths;
    }
};
