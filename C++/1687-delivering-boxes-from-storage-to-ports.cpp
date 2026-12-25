// Time: O(n)
// Space: O(n)
// Topic: Dynamic Programming, Monotonic Deque, Prefix Sum
class Solution {
public:
    int boxDelivering(vector<vector<int>>& boxes, int portsCount, int maxBoxes, int maxWeight) {
        (void)portsCount;
        const int n = boxes.size();
        // trips[i]: fewest trips for the first i boxes. A load j..i-1 costs 2 + its port changes,
        // so with prefix counts of changes a start j has the fixed key trips[j] - changes(j).
        vector<int> trips(n + 1);
        deque<array<int, 3>> starts;  // {j, key, port changes up to box j}, keys increasing
        long long weight = 0;
        int changes = 0, first = 0;
        for (int i = 0; i < n; ++i) {
            changes += i > 0 && boxes[i][0] != boxes[i - 1][0];
            const int key = trips[i] - changes;
            while (!starts.empty() && starts.back()[1] >= key) starts.pop_back();
            starts.push_back({i, key, changes});

            weight += boxes[i][1];
            while (weight > maxWeight || i - first >= maxBoxes) weight -= boxes[first++][1];
            while (starts.front()[0] < first) starts.pop_front();
            trips[i + 1] = starts.front()[1] + changes + 2;
        }
        return trips[n];
    }
};
