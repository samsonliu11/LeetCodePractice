// Time: O((m * n + k) log(m * n)) for k queries
// Space: O(m * n)
// Topic: Heap (Priority Queue), Binary Search, Graph, Union Find
class Solution {
public:
    vector<int> maxPoints(vector<vector<int>>& grid, vector<int>& queries) {
        const int m = grid.size(), n = grid[0].size();
        vector<char> seen(m * n);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> border;
        const auto add = [&](int r, int c) {
            if (r < 0 || c < 0 || r == m || c == n || seen[r * n + c]) return;
            seen[r * n + c] = 1;
            border.emplace(grid[r][c], r * n + c);
        };
        // needed[i]: largest value met before cell i joins; this never decreases.
        vector<int> needed;
        needed.reserve(m * n);
        add(0, 0);
        while (!border.empty()) {
            const auto [value, cell] = border.top();
            border.pop();
            needed.push_back(needed.empty() ? value : max(value, needed.back()));
            add(cell / n - 1, cell % n);
            add(cell / n + 1, cell % n);
            add(cell / n, cell % n - 1);
            add(cell / n, cell % n + 1);
        }
        vector<int> answer;
        answer.reserve(queries.size());
        for (const int query : queries) {
            answer.push_back(lower_bound(needed.begin(), needed.end(), query) - needed.begin());
        }
        return answer;
    }
};
