// Time: O((n + k) log k)
// Space: O(k)
// Topic: Heap, Simulation
class Solution {
public:
    int findCrossingTime(int n, int k, vector<vector<int>>& time) {
        using Event = pair<int, int>;
        using Timeline = priority_queue<Event, vector<Event>, greater<>>;
        // Waiting queues order by (crossing cost, index), so the least efficient worker is on top.
        priority_queue<Event> waitingLeft, waitingRight;
        Timeline putting, picking;
        for (int i = 0; i < k; ++i) waitingLeft.emplace(time[i][0] + time[i][2], i);

        const auto arrive = [&](Timeline& busy, priority_queue<Event>& waiting, int now) {
            while (!busy.empty() && busy.top().first <= now) {
                const int worker = busy.top().second;
                busy.pop();
                waiting.emplace(time[worker][0] + time[worker][2], worker);
            }
        };

        int now = 0, undispatched = n, undelivered = n;
        while (true) {
            arrive(putting, waitingLeft, now);
            arrive(picking, waitingRight, now);
            if (!waitingRight.empty()) {
                const int worker = waitingRight.top().second;
                waitingRight.pop();
                now += time[worker][2];
                if (--undelivered == 0) return now;
                putting.emplace(now + time[worker][3], worker);
            } else if (undispatched > 0 && !waitingLeft.empty()) {
                const int worker = waitingLeft.top().second;
                waitingLeft.pop();
                now += time[worker][0];
                --undispatched;
                picking.emplace(now + time[worker][1], worker);
            } else {
                // Idle bridge: jump to the next worker who finishes picking or putting.
                now = INT_MAX;
                if (!putting.empty()) now = min(now, putting.top().first);
                if (!picking.empty()) now = min(now, picking.top().first);
            }
        }
    }
};
