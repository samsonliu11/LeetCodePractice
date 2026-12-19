// Time: O(n log n)
// Space: O(n)
// Topic: Divide and Conquer, Fenwick Tree

class Solution {
public:
    int reversePairs(vector<int>& nums) {
        vector<long long> a(nums.begin(), nums.end()), buffer(nums.size());
        return static_cast<int>(sortCount(a, buffer, 0, a.size()));
    }

private:
    long long sortCount(vector<long long>& a, vector<long long>& buffer, size_t lo, size_t hi) {
        if (hi - lo <= 1) return 0;
        const size_t mid = lo + (hi - lo) / 2;
        long long count = sortCount(a, buffer, lo, mid) + sortCount(a, buffer, mid, hi);
        // Both halves are sorted, so the matching right pointer only moves forward.
        size_t j = mid;
        for (size_t i = lo; i < mid; ++i) {
            while (j < hi && a[i] > 2 * a[j]) ++j;
            count += j - mid;
        }
        merge(a.begin() + lo, a.begin() + mid, a.begin() + mid, a.begin() + hi, buffer.begin() + lo);
        copy(buffer.begin() + lo, buffer.begin() + hi, a.begin() + lo);
        return count;
    }
};
