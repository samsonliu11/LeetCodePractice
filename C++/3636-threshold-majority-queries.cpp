// Time: O(n * sqrt(q) + q log q)
// Space: O(n + q)
// Topic: Offline Queries, Sliding Window, Counting, Sorting
class Solution {
public:
    vector<int> subarrayMajority(vector<int>& nums, vector<vector<int>>& queries) {
        const int n = nums.size(), q = queries.size();
        vector<int> values(nums), rank(n), order(q), answer(q, -1);
        sort(values.begin(), values.end());
        values.erase(unique(values.begin(), values.end()), values.end());
        for (int i = 0; i < n; ++i) {
            rank[i] = lower_bound(values.begin(), values.end(), nums[i]) - values.begin();
        }
        const int block = max(1, static_cast<int>(n / sqrt(q)));
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) {
            const int x = queries[a][0] / block, y = queries[b][0] / block;
            return x != y ? x < y : queries[a][1] < queries[b][1];
        });
        vector<int> count(values.size());
        pair<int, int> mode;
        // Most frequent value first, then the smallest one.
        const auto add = [&](int i) {
            const int times = ++count[rank[i]];
            if (times > mode.first || (times == mode.first && rank[i] < mode.second)) mode = {times, rank[i]};
        };
        int current = -1, start = 0, right = 0;
        for (const int id : order) {
            const int l = queries[id][0], r = queries[id][1];
            if (l / block != current) {
                current = l / block;
                start = right = min(n, (current + 1) * block);
                fill(count.begin(), count.end(), 0);
                mode = {0, 0};
            }
            // The part from start only grows; elements left of it are added temporarily.
            for (; right <= r; ++right) add(right);
            const auto saved = mode;
            const int end = min(start, r + 1);
            for (int i = l; i < end; ++i) add(i);
            if (mode.first >= queries[id][2]) answer[id] = values[mode.second];
            for (int i = l; i < end; ++i) --count[rank[i]];
            mode = saved;
        }
        return answer;
    }
};
