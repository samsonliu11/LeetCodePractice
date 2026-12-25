// Time: O(n^2)
// Space: O(n)
// Topic: Dynamic Programming, Math
class Solution {
public:
    int minSkips(vector<int>& dist, int speed, int hoursBefore) {
        const int n = dist.size();
        // Times are multiples of 1 / speed hours; reach[j] is the earliest arrival after j skips.
        vector<long long> reach(n, 1e18);
        reach[0] = 0;
        for (int i = 0; i + 1 < n; ++i) {
            for (int j = i + 1; j >= 0; --j) {
                const long long rested = (reach[j] + dist[i] + speed - 1) / speed * speed;
                reach[j] = j ? min(rested, reach[j - 1] + dist[i]) : rested;
            }
        }
        for (int j = 0; j < n; ++j) {
            if (reach[j] + dist[n - 1] <= static_cast<long long>(hoursBefore) * speed) return j;
        }
        return -1;
    }
};
