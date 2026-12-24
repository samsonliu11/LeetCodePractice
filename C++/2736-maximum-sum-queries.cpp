// Time: O((n + q) log(n + q))
// Space: O(n + q)
// Topic: Monotonic Stack, Binary Search, Sorting
class Solution {
public:
    vector<int> maximumSumQueries(vector<int>& nums1, vector<int>& nums2, vector<vector<int>>& queries) {
        vector<pair<int, int>> points;
        points.reserve(nums1.size());
        for (size_t i = 0; i < nums1.size(); ++i) points.emplace_back(nums1[i], nums2[i]);
        sort(points.rbegin(), points.rend());
        vector<int> order(queries.size());
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) { return queries[a][0] > queries[b][0]; });

        // Undominated (y, x + y) pairs: y ascends while the sum descends.
        vector<pair<int, int>> frontier;
        vector<int> answer(queries.size(), -1);
        size_t next = 0;
        for (int id : order) {
            for (; next < points.size() && points[next].first >= queries[id][0]; ++next) {
                const auto [x, y] = points[next];
                // Earlier points have x at least as large, so a smaller y is useless.
                if (!frontier.empty() && frontier.back().first >= y) continue;
                while (!frontier.empty() && frontier.back().second <= x + y) frontier.pop_back();
                frontier.emplace_back(y, x + y);
            }
            const auto it = lower_bound(frontier.begin(), frontier.end(), pair{queries[id][1], 0});
            if (it != frontier.end()) answer[id] = it->second;
        }
        return answer;
    }
};
