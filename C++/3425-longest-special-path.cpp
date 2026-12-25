// Time: O(n + v) for values up to v
// Space: O(n + v)
// Topic: Tree, Depth-First Search, Sliding Window, Hash Table
class Solution {
public:
    vector<int> longestSpecialPath(vector<vector<int>>& edges, vector<int>& nums) {
        const int n = nums.size();
        vector<vector<pair<int, int>>> graph(n);
        for (const auto& edge : edges) {
            graph[edge[0]].emplace_back(edge[1], edge[2]);
            graph[edge[1]].emplace_back(edge[0], edge[2]);
        }
        struct Frame {
            int node, parent, first, previous;
            size_t next;
        };
        // last[value]: 1 + depth of its latest occurrence on the current root path.
        vector<int> last(*max_element(nums.begin(), nums.end()) + 1), length{0};
        vector<Frame> path{{0, -1, 0, 0, 0}};
        last[nums[0]] = 1;
        int longest = 0, nodes = 1;
        while (!path.empty()) {
            Frame& top = path.back();
            if (top.next == graph[top.node].size()) {
                last[nums[top.node]] = top.previous;
                path.pop_back();
                length.pop_back();
                continue;
            }
            const auto [child, weight] = graph[top.node][top.next++];
            if (child == top.parent) continue;
            const int depth = path.size(), previous = last[nums[child]];
            const int first = max(top.first, previous);
            length.push_back(length.back() + weight);
            last[nums[child]] = depth + 1;
            const int span = length[depth] - length[first], count = depth - first + 1;
            if (span > longest || (span == longest && count < nodes)) {
                longest = span;
                nodes = count;
            }
            path.push_back({child, top.node, first, previous, 0});
        }
        return {longest, nodes};
    }
};
