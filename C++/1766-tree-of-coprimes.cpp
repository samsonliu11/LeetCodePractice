// Time: O(n * v + v^2 * log v) for values up to v = 50
// Space: O(n + v^2)
// Topic: Tree, Depth-First Search, Number Theory
class Solution {
public:
    vector<int> getCoprimes(vector<int>& nums, vector<vector<int>>& edges) {
        constexpr int limit = 50;
        const int n = nums.size();
        vector<vector<int>> coprime(limit + 1), tree(n);
        for (int a = 1; a <= limit; ++a) {
            for (int b = 1; b <= limit; ++b) {
                if (gcd(a, b) == 1) coprime[a].push_back(b);
            }
        }
        for (const auto& edge : edges) {
            tree[edge[0]].push_back(edge[1]);
            tree[edge[1]].push_back(edge[0]);
        }

        vector<int> answer(n, -1), depth(n, -1);
        // on_path[v]: nodes with value v on the current root path, deepest last.
        vector<vector<int>> on_path(limit + 1);
        // An explicit stack avoids deep recursion; ~node marks leaving the node.
        vector<int> stack{0};
        depth[0] = 0;
        while (!stack.empty()) {
            const int node = stack.back();
            stack.pop_back();
            if (node < 0) {
                on_path[nums[~node]].pop_back();
                continue;
            }
            for (int value : coprime[nums[node]]) {
                if (on_path[value].empty()) continue;
                const int candidate = on_path[value].back();
                int& nearest = answer[node];
                if (nearest < 0 || depth[candidate] > depth[nearest]) nearest = candidate;
            }
            on_path[nums[node]].push_back(node);
            stack.push_back(~node);
            for (int child : tree[node]) {
                if (depth[child] >= 0) continue;
                depth[child] = depth[node] + 1;
                stack.push_back(child);
            }
        }
        return answer;
    }
};
