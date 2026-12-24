// Time: O(n log n + n * T) for time horizon T
// Space: O(T) auxiliary; sorts the input in place
// Topic: Greedy, Intervals
class Solution {
public:
    int findMinimumTime(vector<vector<int>>& tasks) {
        sort(tasks.begin(), tasks.end(), [](const vector<int>& a, const vector<int>& b) { return a[1] < b[1]; });
        vector<char> running(tasks.back()[1] + 1);
        int total = 0;
        for (const vector<int>& task : tasks) {
            const int start = task[0], end = task[1];
            int missing = task[2] - count(running.begin() + start, running.begin() + end + 1, 1);
            // The latest free seconds are the ones later tasks are most likely to share.
            for (int second = end; missing > 0; --second) {
                if (running[second]) continue;
                running[second] = 1;
                ++total;
                --missing;
            }
        }
        return total;
    }
};
