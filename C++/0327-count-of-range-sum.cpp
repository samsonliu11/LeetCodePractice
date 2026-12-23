// Time: O(n log n)
// Space: O(n)
// Topic: Prefix Sum, Merge Sort
class Solution {
public:
    int countRangeSum(vector<int>& nums, int lower, int upper) {
        vector<long long> prefix(nums.size() + 1, 0);
        for (size_t i = 0; i < nums.size(); ++i) prefix[i + 1] = prefix[i] + nums[i];
        vector<long long> buffer(prefix.size());
        return static_cast<int>(countAndSort(prefix, buffer, 0, prefix.size(), lower, upper));
    }

private:
    static long long countAndSort(vector<long long>& prefix, vector<long long>& buffer, size_t begin,
                                  size_t end, int lower, int upper) {
        if (end - begin < 2) return 0;
        const size_t middle = begin + (end - begin) / 2;
        long long count = countAndSort(prefix, buffer, begin, middle, lower, upper) +
                          countAndSort(prefix, buffer, middle, end, lower, upper);
        // Both window bounds only move right as the left prefix grows.
        size_t low = middle, high = middle;
        for (size_t i = begin; i < middle; ++i) {
            while (low < end && prefix[low] - prefix[i] < lower) ++low;
            while (high < end && prefix[high] - prefix[i] <= upper) ++high;
            count += static_cast<long long>(high - low);
        }
        merge(prefix.begin() + begin, prefix.begin() + middle, prefix.begin() + middle,
              prefix.begin() + end, buffer.begin() + begin);
        copy(buffer.begin() + begin, buffer.begin() + end, prefix.begin() + begin);
        return count;
    }
};
