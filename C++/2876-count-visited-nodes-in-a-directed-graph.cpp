// Time: O(n)
// Space: O(n)
// Topic: Graph, Simulation
class Solution {
public:
    vector<int> countVisitedNodes(vector<int>& edges) {
        const int n = edges.size();
        vector<int> answer(n), position(n, -1), walk;
        for (int start = 0; start < n; ++start) {
            walk.clear();
            int node = start;
            for (; answer[node] == 0 && position[node] < 0; node = edges[node]) {
                position[node] = walk.size();
                walk.push_back(node);
            }
            // An unsolved stop lies on this walk, and everything from it onwards is a new cycle.
            if (answer[node] == 0) {
                const int first = position[node], length = walk.size() - first;
                for (int i = 0; i < length; ++i) answer[walk[first + i]] = length;
                walk.resize(first);
            }
            for (; !walk.empty(); walk.pop_back()) {
                answer[walk.back()] = answer[edges[walk.back()]] + 1;
            }
        }
        return answer;
    }
};
