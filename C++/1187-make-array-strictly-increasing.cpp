// Time: O(n^2 + m log m)
// Space: O(n + m)
// Topic: Dynamic Programming, Binary Search, Sorting
class Solution {
public:
    int makeArrayIncreasing(vector<int>& arr1, vector<int>& arr2) {
        vector<int> pool(arr2);
        sort(pool.begin(), pool.end());
        pool.erase(unique(pool.begin(), pool.end()), pool.end());
        // Sentinels that are always kept bound the first and the last replaced block.
        vector<int> values{-1};
        values.insert(values.end(), arr1.begin(), arr1.end());
        values.push_back(INT_MAX);

        const int n = values.size();
        constexpr int unreachable = INT_MAX / 2;
        // cost[i]: fewest replacements before position i when values[i] is kept.
        vector<int> cost(n, unreachable), larger(n);
        cost[0] = 0;
        for (int i = 0; i < n; ++i) {
            const int smaller = static_cast<int>(
                lower_bound(pool.begin(), pool.end(), values[i]) - pool.begin());
            larger[i] = static_cast<int>(
                upper_bound(pool.begin(), pool.end(), values[i]) - pool.begin());
            for (int last = i - 1; last >= 0; --last) {
                // Everything between two kept positions is replaced by consecutive pool values.
                const int gap = i - last - 1;
                if (values[last] < values[i] && larger[last] + gap <= smaller) {
                    cost[i] = min(cost[i], cost[last] + gap);
                }
            }
        }
        return cost[n - 1] >= unreachable ? -1 : cost[n - 1];
    }
};
