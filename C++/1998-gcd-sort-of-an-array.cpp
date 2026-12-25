// Time: O(n log n + v log log v + n log v) for largest value v
// Space: O(n + v)
// Topic: Union-Find, Number Theory, Sorting
class Solution {
public:
    bool gcdSort(vector<int>& nums) {
        const int highest = *max_element(nums.begin(), nums.end());
        vector<int> factor(highest + 1), parent(highest + 1);
        iota(parent.begin(), parent.end(), 0);
        for (int prime = 2; prime <= highest; ++prime) {
            if (factor[prime]) continue;
            for (int num = prime; num <= highest; num += prime) factor[num] = prime;
        }
        const auto find = [&](int x) {
            while (parent[x] != x) x = parent[x] = parent[parent[x]];
            return x;
        };
        // Joining each number with its prime factors links everything swappable, even indirectly.
        for (int num : nums) {
            for (int rest = num; rest > 1; rest /= factor[rest]) {
                parent[find(num)] = find(factor[rest]);
            }
        }
        vector<int> sorted(nums);
        sort(sorted.begin(), sorted.end());
        for (size_t i = 0; i < nums.size(); ++i) {
            if (find(nums[i]) != find(sorted[i])) return false;
        }
        return true;
    }
};
