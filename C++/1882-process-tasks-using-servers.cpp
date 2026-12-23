// Time: O((n + m) log n)
// Space: O(n)
// Topic: Heap, Simulation
class Solution {
public:
    vector<int> assignTasks(vector<int>& servers, vector<int>& tasks) {
        using Server = pair<int, int>;
        using Busy = pair<long long, Server>;
        vector<Server> initial;
        initial.reserve(servers.size());
        for (int i = 0; i < static_cast<int>(servers.size()); ++i) initial.emplace_back(servers[i], i);
        priority_queue<Server, vector<Server>, greater<>> available(greater<>(), std::move(initial));
        priority_queue<Busy, vector<Busy>, greater<>> busy;

        vector<int> assigned;
        assigned.reserve(tasks.size());
        long long now = 0;
        for (size_t second = 0; second < tasks.size(); ++second) {
            now = max(now, static_cast<long long>(second));
            // With no server free, queued tasks wait for the earliest completion.
            if (available.empty()) now = max(now, busy.top().first);
            while (!busy.empty() && busy.top().first <= now) {
                available.push(busy.top().second);
                busy.pop();
            }
            const Server server = available.top();
            available.pop();
            assigned.push_back(server.second);
            busy.emplace(now + tasks[second], server);
        }
        return assigned;
    }
};
