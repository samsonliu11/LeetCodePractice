// Time: O((n + e + q) * alpha(n))
// Space: O(n)
// Topic: Union-Find, Bit Manipulation, Graph
class Solution {
public:
    vector<int> minimumCost(int n, vector<vector<int>>& edges, vector<vector<int>>& query) {
        vector<int> parent(n), cost(n, -1);
        iota(parent.begin(), parent.end(), 0);
        const auto find = [&](int x) {
            while (parent[x] != x) x = parent[x] = parent[parent[x]];
            return x;
        };
        // A walk may use every edge of its component, so the component AND is always reachable.
        for (const auto& edge : edges) {
            const int a = find(edge[0]), b = find(edge[1]);
            parent[a] = b;
            cost[b] &= cost[a] & edge[2];
        }
        vector<int> answer;
        answer.reserve(query.size());
        for (const auto& q : query) {
            const int root = find(q[0]);
            answer.push_back(root == find(q[1]) ? cost[root] : -1);
        }
        return answer;
    }
};
