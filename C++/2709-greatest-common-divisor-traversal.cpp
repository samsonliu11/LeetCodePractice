// Time: O(v log log v + n log v) for values up to v
// Space: O(v)
// Topic: Union-Find, Number Theory
class Solution {
public:
    bool canTraverseAllPairs(vector<int>& nums) {
        if (nums.size() == 1) return true;
        const int limit = *max_element(nums.begin(), nums.end());
        vector<int> factor(limit + 1), parent(limit + 1);
        iota(factor.begin(), factor.end(), 0);
        iota(parent.begin(), parent.end(), 0);
        for (int p = 2; p * p <= limit; ++p) {
            if (factor[p] != p) continue;
            for (int m = p * p; m <= limit; m += p) factor[m] = p;
        }
        const auto find = [&](int x) {
            while (parent[x] != x) x = parent[x] = parent[parent[x]];
            return x;
        };
        for (const int value : nums) {
            if (value == 1) return false;
            for (int rest = value; rest > 1; rest /= factor[rest]) {
                parent[find(factor[rest])] = find(value);
            }
        }
        const int root = find(nums[0]);
        return all_of(nums.begin(), nums.end(), [&](int value) { return find(value) == root; });
    }
};
