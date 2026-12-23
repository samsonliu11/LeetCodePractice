// Time: O(V + E)
// Space: O(V + E)
// Topic: Graph, Bridge Finding
class Solution {
public:
    vector<vector<int>> criticalConnections(int n, vector<vector<int>>& connections) {
        vector<vector<int>> incident(n);
        for (int id = 0; id < static_cast<int>(connections.size()); ++id) {
            incident[connections[id][0]].push_back(id);
            incident[connections[id][1]].push_back(id);
        }

        // An explicit stack avoids overflow on path-like networks.
        struct Frame {
            int node;
            int parentEdge;
            size_t next;
        };
        vector<int> order(n, -1), low(n);
        vector<vector<int>> bridges;
        vector<Frame> stack{{0, -1, 0}};
        int timer = 0;
        order[0] = low[0] = timer++;
        while (!stack.empty()) {
            const int node = stack.back().node;
            const int parentEdge = stack.back().parentEdge;
            if (stack.back().next < incident[node].size()) {
                const int id = incident[node][stack.back().next++];
                if (id == parentEdge) continue;
                const int other = connections[id][0] ^ connections[id][1] ^ node;
                if (order[other] == -1) {
                    order[other] = low[other] = timer++;
                    stack.push_back({other, id, 0});
                } else {
                    low[node] = min(low[node], order[other]);
                }
                continue;
            }
            stack.pop_back();
            if (stack.empty()) break;
            const int parent = stack.back().node;
            low[parent] = min(low[parent], low[node]);
            if (low[node] > order[parent]) bridges.push_back(connections[parentEdge]);
        }
        return bridges;
    }
};
