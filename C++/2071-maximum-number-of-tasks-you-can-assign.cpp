// Time: O(n log n + m log m + min(n, m) * log min(n, m))
// Space: O(min(n, m)) auxiliary; sorts the inputs in place
// Topic: Binary Search, Greedy, Monotonic Deque
class Solution {
public:
    int maxTaskAssign(vector<int>& tasks, vector<int>& workers, int pills, int strength) {
        sort(tasks.begin(), tasks.end());
        sort(workers.begin(), workers.end());
        int low = 0, high = min(tasks.size(), workers.size());
        while (low < high) {
            const int count = (low + high + 1) / 2;
            if (feasible(tasks, workers, pills, strength, count)) {
                low = count;
            } else {
                high = count - 1;
            }
        }
        return low;
    }

private:
    // Matches the easiest `count` tasks with the strongest `count` workers, weakest worker first.
    static bool feasible(const vector<int>& tasks, const vector<int>& workers, int pills, int strength, int count) {
        deque<int> reachable;
        int next = 0;
        for (size_t w = workers.size() - count; w < workers.size(); ++w) {
            // Tasks within reach of a pill stay sorted because both sequences ascend.
            while (next < count && tasks[next] <= static_cast<long long>(workers[w]) + strength) {
                reachable.push_back(tasks[next++]);
            }
            if (reachable.empty()) return false;
            if (reachable.front() <= workers[w]) {
                reachable.pop_front();
            } else {
                // A forced pill should absorb the hardest task it can.
                if (pills-- == 0) return false;
                reachable.pop_back();
            }
        }
        return true;
    }
};
