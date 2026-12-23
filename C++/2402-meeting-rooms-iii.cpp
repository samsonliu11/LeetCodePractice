// Time: O(m log m + (m + n) log n)
// Space: O(n + log m)
// Topic: Heap, Simulation
class Solution {
public:
    int mostBooked(int n, vector<vector<int>>& meetings) {
        sort(meetings.begin(), meetings.end());
        priority_queue<int, vector<int>, greater<>> available;
        for (int room = 0; room < n; ++room) available.push(room);
        // Ordering by (end, room) resolves simultaneous endings to the lowest room.
        using Booking = pair<long long, int>;
        priority_queue<Booking, vector<Booking>, greater<>> occupied;

        vector<int> held(n, 0);
        for (const vector<int>& meeting : meetings) {
            const long long start = meeting[0];
            const long long duration = meeting[1] - meeting[0];
            while (!occupied.empty() && occupied.top().first <= start) {
                available.push(occupied.top().second);
                occupied.pop();
            }
            int room;
            long long begin = start;
            if (available.empty()) {
                tie(begin, room) = occupied.top();
                occupied.pop();
            } else {
                room = available.top();
                available.pop();
            }
            occupied.emplace(begin + duration, room);
            ++held[room];
        }
        return static_cast<int>(max_element(held.begin(), held.end()) - held.begin());
    }
};
