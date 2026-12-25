// Time: O(n)
// Space: O(n)
// Topic: Prefix Sum, Counting, Fenwick Tree
class Solution {
public:
    long long countMajoritySubarrays(vector<int>& nums, int target) {
        const int n = nums.size();
        // seen[b]: earlier prefixes with balance b - n, where target counts +1 and others -1.
        vector<int> seen(2 * n + 1);
        seen[n] = 1;
        long long total = 0;
        int balance = n, smaller = 0;
        for (const int x : nums) {
            // The balance moves by one, so just one bucket enters or leaves the smaller ones.
            if (x == target) smaller += seen[balance++];
            else smaller -= seen[--balance];
            total += smaller;
            ++seen[balance];
        }
        return total;
    }
};
