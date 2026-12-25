// Time: O(n + d log d) for d duplicate or replacement items, O(n log n) at worst
// Space: O(n)
// Topic: Greedy, Quickselect, Sorting
class Solution {
public:
    long long findMaximumElegance(vector<vector<int>>& items, int k) {
        const int n = items.size();
        vector<pair<int, int>> pool;
        pool.reserve(n);
        for (const auto& item : items) pool.emplace_back(item[0], item[1]);
        // Only the split into the k most profitable items and the rest matters.
        if (k < n) nth_element(pool.begin(), pool.begin() + k, pool.end(), greater<>());
        // chosen[c]: best chosen profit of category c; other chosen items of c are spare.
        vector<int> chosen(n + 1), outside(n + 1), spare, fresh;
        long long profit = 0, categories = 0;
        for (int i = 0; i < k; ++i) {
            const auto [value, category] = pool[i];
            profit += value;
            if (chosen[category]) spare.push_back(min(value, chosen[category]));
            else ++categories;
            chosen[category] = max(chosen[category], value);
        }
        for (int i = k; i < n; ++i) {
            const auto [value, category] = pool[i];
            if (!chosen[category]) outside[category] = max(outside[category], value);
        }
        for (const int value : outside) {
            if (value) fresh.push_back(value);
        }
        // Trade the cheapest spare items for the best items of new categories.
        sort(spare.begin(), spare.end());
        sort(fresh.begin(), fresh.end(), greater<>());
        long long best = profit + categories * categories;
        for (size_t i = 0; i < min(spare.size(), fresh.size()); ++i) {
            profit += fresh[i] - spare[i];
            ++categories;
            best = max(best, profit + categories * categories);
        }
        return best;
    }
};
