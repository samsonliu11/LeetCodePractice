// Time: O(E log E + Q log Q + (E + Q) * alpha(n))
// Space: O(n + Q) auxiliary; sorts edgeList in place
// Topic: Graph, Union-Find, Sorting
class Solution {
public:
    vector<bool> distanceLimitedPathsExist(int n, vector<vector<int>>& edgeList, vector<vector<int>>& queries) {
        sort(edgeList.begin(), edgeList.end(),
             [](const vector<int>& a, const vector<int>& b) { return a[2] < b[2]; });
        vector<int> order(queries.size());
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) { return queries[a][2] < queries[b][2]; });

        // Negative entries mark roots and store the component size.
        vector<int> parent(n, -1);
        const auto find = [&](int node) {
            while (parent[node] >= 0) {
                if (parent[parent[node]] >= 0) parent[node] = parent[parent[node]];
                node = parent[node];
            }
            return node;
        };
        vector<bool> answer(queries.size());
        size_t next = 0;
        for (int id : order) {
            for (; next < edgeList.size() && edgeList[next][2] < queries[id][2]; ++next) {
                int a = find(edgeList[next][0]), b = find(edgeList[next][1]);
                if (a == b) continue;
                if (parent[a] > parent[b]) swap(a, b);
                parent[a] += parent[b];
                parent[b] = a;
            }
            answer[id] = find(queries[id][0]) == find(queries[id][1]);
        }
        return answer;
    }
};
