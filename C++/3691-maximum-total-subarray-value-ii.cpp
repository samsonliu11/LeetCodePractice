// Time: O((n + k) log n)
// Space: O(n log n)
// Topic: Heap, Sparse Table, Greedy
class Solution {
public:
    long long maxTotalValue(vector<int>& nums, int k) {
        const int n = nums.size();
        vector<vector<int>> high{nums}, low{nums};
        for (int span = 1; 2 * span <= n; span *= 2) {
            const auto &top = high.back(), &bottom = low.back();
            vector<int> up(n - 2 * span + 1), down(up.size());
            for (size_t i = 0; i < up.size(); ++i) {
                up[i] = max(top[i], top[i + span]);
                down[i] = min(bottom[i], bottom[i + span]);
            }
            high.push_back(std::move(up));
            low.push_back(std::move(down));
        }
        const auto value = [&](int l, int r) {
            const int level = 31 - __builtin_clz(r - l + 1), other = r - (1 << level) + 1;
            return max(high[level][l], high[level][other]) - min(low[level][l], low[level][other]);
        };
        // For a fixed left end, shortening the subarray never increases its value.
        priority_queue<tuple<int, int, int>> pending;
        for (int l = 0; l < n; ++l) pending.emplace(value(l, n - 1), l, n - 1);
        long long total = 0;
        while (k-- > 0) {
            const auto [best, l, r] = pending.top();
            pending.pop();
            if (best == 0) break;
            total += best;
            if (l < r) pending.emplace(value(l, r - 1), l, r - 1);
        }
        return total;
    }
};
