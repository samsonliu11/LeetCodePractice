// Time: O(n log n)
// Space: O(n)
// Topic: Divide and Conquer

class Solution {
public:
    int countRangeSum(vector<int>& nums, int lower, int upper) {
        vector<long long> pre(nums.size() + 1, 0);
        for (size_t i = 0; i < nums.size(); ++i) pre[i + 1] = pre[i] + nums[i];
        vector<long long> buf(pre.size());
        return sortCount(pre, buf, 0, pre.size(), lower, upper);
    }

private:
    static long long sortCount(vector<long long>& a, vector<long long>& buf, int lo, int hi,
                               long long lower, long long upper) {
        if (hi - lo <= 1) return 0;
        const int mid = lo + (hi - lo) / 2;
        long long count = sortCount(a, buf, lo, mid, lower, upper) + sortCount(a, buf, mid, hi, lower, upper);
        // For each right prefix, the valid left prefixes form a window that slides monotonically.
        int l = lo, r = lo;
        for (int j = mid; j < hi; ++j) {
            while (l < mid && a[j] - a[l] > upper) ++l;
            while (r < mid && a[j] - a[r] >= lower) ++r;
            count += r - l;
        }
        merge(a.begin() + lo, a.begin() + mid, a.begin() + mid, a.begin() + hi, buf.begin() + lo);
        copy(buf.begin() + lo, buf.begin() + hi, a.begin() + lo);
        return count;
    }
};
