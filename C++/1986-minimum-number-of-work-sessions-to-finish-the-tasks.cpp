// Time: O(n * 2^n)
// Space: O(2^n)
// Topic: Dynamic Programming, Bitmask
class Solution {
public:
    int minSessions(vector<int>& tasks, int sessionTime) {
        const int n = static_cast<int>(tasks.size());
        // Fewest sessions first, then least time used in the last one.
        vector<pair<int, int>> best(1 << n, {INT_MAX, 0});
        best[0] = {0, sessionTime};
        for (int done = 0; done < (1 << n); ++done) {
            const auto [sessions, used] = best[done];
            for (int task = 0; task < n; ++task) {
                if (done >> task & 1) continue;
                const pair<int, int> next = used + tasks[task] <= sessionTime
                                                ? make_pair(sessions, used + tasks[task])
                                                : make_pair(sessions + 1, tasks[task]);
                pair<int, int>& target = best[done | 1 << task];
                target = min(target, next);
            }
        }
        return best.back().first;
    }
};
