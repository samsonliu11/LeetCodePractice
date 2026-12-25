// Time: O(n + t log t + c) for coordinate range c
// Space: O(c)
// Topic: Greedy, Intervals, Sorting
class Solution {
public:
    int minSelection(vector<vector<int>>& availableIntervals, vector<vector<int>>& targetIntervals) {
        constexpr int kLimit = 100000;
        // reach[x]: furthest end among intervals that start at x or earlier.
        vector<int> reach(kLimit + 1);
        for (const auto& interval : availableIntervals) reach[interval[0]] = max(reach[interval[0]], interval[1]);
        for (int x = 1; x <= kLimit; ++x) reach[x] = max(reach[x], reach[x - 1]);
        sort(targetIntervals.begin(), targetIntervals.end());
        int chosen = 0, covered = 0;
        for (const auto& target : targetIntervals) {
            if (target[0] > covered) {
                // The start itself is the leftmost open point.
                if (reach[target[0]] < target[0]) return -1;
                covered = reach[target[0]];
                ++chosen;
            }
            while (covered < target[1]) {
                // Points just right of the covered part need an overlapping interval.
                if (reach[covered] == covered) return -1;
                covered = reach[covered];
                ++chosen;
            }
        }
        return chosen;
    }
};
