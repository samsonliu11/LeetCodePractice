// Time: O(n)
// Space: O(n)
// Topic: Graph, Breadth-First Search, Hash Table
class Solution {
public:
    int minJumps(vector<int>& arr) {
        const int n = arr.size();
        unordered_map<int, vector<int>> same;
        for (int i = 0; i < n; ++i) same[arr[i]].push_back(i);

        vector<int> steps(n, -1), queue{0};
        steps[0] = 0;
        for (size_t head = 0; steps[n - 1] < 0; ++head) {
            const int at = queue[head];
            const auto visit = [&](int to) {
                if (to < 0 || to >= n || steps[to] >= 0) return;
                steps[to] = steps[at] + 1;
                queue.push_back(to);
            };
            visit(at + 1);
            visit(at - 1);
            // The first visit to a value reaches its whole group, so the group is used once.
            vector<int>& group = same[arr[at]];
            for (int to : group) visit(to);
            group.clear();
        }
        return steps[n - 1];
    }
};
