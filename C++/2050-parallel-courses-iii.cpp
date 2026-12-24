// Time: O(n + E)
// Space: O(n + E)
// Topic: Graph, Topological Sort, Dynamic Programming
class Solution {
public:
    int minimumTime(int n, vector<vector<int>>& relations, vector<int>& time) {
        vector<vector<int>> unlocks(n);
        vector<int> pending(n), start(n);
        for (const vector<int>& relation : relations) {
            unlocks[relation[0] - 1].push_back(relation[1] - 1);
            ++pending[relation[1] - 1];
        }
        vector<int> ready;
        for (int course = 0; course < n; ++course) {
            if (pending[course] == 0) ready.push_back(course);
        }
        int finish = 0;
        while (!ready.empty()) {
            const int course = ready.back();
            ready.pop_back();
            const int done = start[course] + time[course];
            finish = max(finish, done);
            for (int next : unlocks[course]) {
                start[next] = max(start[next], done);
                if (--pending[next] == 0) ready.push_back(next);
            }
        }
        return finish;
    }
};
