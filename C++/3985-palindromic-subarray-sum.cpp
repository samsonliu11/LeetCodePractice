// Time: O(n)
// Space: O(n)
// Topic: Palindrome, Prefix Sum, Two Pointers
class Solution {
public:
    long long getSum(vector<int>& nums) {
        const int n = nums.size(), size = 2 * n + 1;
        // Zeros between the numbers make every palindrome odd and leave the sums alone.
        vector<int> spaced(size);
        for (int i = 0; i < n; ++i) spaced[2 * i + 1] = nums[i];
        vector<long long> sums(size + 1);
        for (int i = 0; i < size; ++i) sums[i + 1] = sums[i] + spaced[i];
        // reach[c]: how far the longest palindrome around c extends to each side.
        vector<int> reach(size);
        long long best = 0;
        for (int center = 0, middle = 0; center < size; ++center) {
            const int end = middle + reach[middle];
            int r = center < end ? min(end - center, reach[2 * middle - center]) : 0;
            while (center > r && center + r + 1 < size && spaced[center - r - 1] == spaced[center + r + 1]) ++r;
            reach[center] = r;
            if (center + r > end) middle = center;
            best = max(best, sums[center + r + 1] - sums[center - r]);
        }
        return best;
    }
};
