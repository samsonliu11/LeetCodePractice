// Time: O(n + v log v) for values up to v
// Space: O(n + v)
// Topic: Tree, Depth-First Search, Number Theory, Counting
class Solution {
public:
    long long sumOfAncestors(int n, vector<vector<int>>& edges, vector<int>& nums) {
        const int limit = *max_element(nums.begin(), nums.end());
        // kernel[x]: x without its largest square divisor; equal kernels give square products.
        vector<int> kernel(limit + 1), onPath(limit + 1);
        for (int s = 1; s * s <= limit; ++s) {
            for (int j = 1; s * s * j <= limit; ++j) kernel[s * s * j] = j;
        }
        vector<vector<int>> graph(n);
        for (const auto& edge : edges) {
            graph[edge[0]].push_back(edge[1]);
            graph[edge[1]].push_back(edge[0]);
        }
        long long total = 0;
        vector<int> parent(n, -1), stack{0};
        while (!stack.empty()) {
            const int v = stack.back();
            stack.pop_back();
            if (v < 0) {
                --onPath[kernel[nums[~v]]];
                continue;
            }
            total += onPath[kernel[nums[v]]]++;
            stack.push_back(~v);
            for (const int child : graph[v]) {
                if (child == parent[v]) continue;
                parent[child] = v;
                stack.push_back(child);
            }
        }
        return total;
    }
};
