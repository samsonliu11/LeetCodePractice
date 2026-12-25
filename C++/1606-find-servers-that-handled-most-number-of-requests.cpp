// Time: O((n + k) log k)
// Space: O(k)
// Topic: Heap, Simulation
class Solution {
public:
    vector<int> busiestServers(int k, vector<int>& arrival, vector<int>& load) {
        const int n = arrival.size();
        // Idle servers, keyed by the first request index i >= now with i % k == server.
        priority_queue<int, vector<int>, greater<int>> idle;
        for (int server = 0; server < k; ++server) idle.push(server);
        // Busy servers by finish time; the end of a request may reach 2 * 10^9.
        using Job = pair<long long, int>;
        priority_queue<Job, vector<Job>, greater<Job>> busy;
        const auto turn = [k](int server, int now) { return now + ((server - now) % k + k) % k; };
        vector<int> handled(k);
        for (int i = 0; i < n; ++i) {
            // Only the key i - 1 can have expired, so this moves at most one server.
            while (!idle.empty() && idle.top() < i) {
                idle.push(idle.top() + k);
                idle.pop();
            }
            while (!busy.empty() && busy.top().first <= arrival[i]) {
                idle.push(turn(busy.top().second, i));
                busy.pop();
            }
            if (idle.empty()) continue;
            const int server = idle.top() % k;
            idle.pop();
            ++handled[server];
            busy.push({static_cast<long long>(arrival[i]) + load[i], server});
        }
        const int most = *max_element(handled.begin(), handled.end());
        vector<int> busiest;
        for (int server = 0; server < k; ++server) {
            if (handled[server] == most) busiest.push_back(server);
        }
        return busiest;
    }
};
