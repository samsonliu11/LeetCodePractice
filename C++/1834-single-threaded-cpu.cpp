// Time: O(n log n)
// Space: O(n)
// Topic: Heap, Simulation
class Solution {
public:
    vector<int> getOrder(vector<vector<int>>& tasks) {
        const int n = static_cast<int>(tasks.size());
        vector<int> arrival(n);
        iota(arrival.begin(), arrival.end(), 0);
        sort(arrival.begin(), arrival.end(), [&](int a, int b) { return tasks[a][0] < tasks[b][0]; });

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> ready;
        vector<int> order;
        order.reserve(n);
        long long now = 0;
        for (int i = 0; i < n || !ready.empty();) {
            if (ready.empty()) now = max<long long>(now, tasks[arrival[i]][0]);
            for (; i < n && tasks[arrival[i]][0] <= now; ++i) {
                ready.emplace(tasks[arrival[i]][1], arrival[i]);
            }
            const auto [duration, task] = ready.top();
            ready.pop();
            order.push_back(task);
            now += duration;
        }
        return order;
    }
};
