// Time: O(n)
// Space: O(n)
// Topic: Greedy, Intervals
class Solution {
public:
    int minTaps(int n, vector<int>& ranges) {
        // reach[l]: furthest point watered by a tap whose area begins at l.
        vector<int> reach(n + 1);
        for (int i = 0; i <= n; ++i) {
            int& end = reach[max(0, i - ranges[i])];
            end = max(end, i + ranges[i]);
        }
        int taps = 0, covered = 0, furthest = 0;
        for (int x = 0; x < n; ++x) {
            furthest = max(furthest, reach[x]);
            if (x < covered) continue;
            // The covered part ends here: open the tap that reaches furthest.
            if (furthest <= x) return -1;
            covered = furthest;
            ++taps;
        }
        return taps;
    }
};
