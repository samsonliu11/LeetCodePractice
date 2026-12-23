// Time: O(n log n)
// Space: O(n)
// Topic: Sweep Line, Heap
class Solution {
public:
    vector<vector<int>> getSkyline(vector<vector<int>>& buildings) {
        vector<int> edges;
        edges.reserve(2 * buildings.size());
        for (const vector<int>& building : buildings) {
            edges.push_back(building[0]);
            edges.push_back(building[1]);
        }
        sort(edges.begin(), edges.end());
        edges.erase(unique(edges.begin(), edges.end()), edges.end());

        priority_queue<pair<int, int>> active;
        vector<vector<int>> skyline;
        size_t next = 0;
        for (int x : edges) {
            for (; next < buildings.size() && buildings[next][0] <= x; ++next) {
                active.emplace(buildings[next][2], buildings[next][1]);
            }
            // Expired buildings below the top cannot affect the current height.
            while (!active.empty() && active.top().second <= x) active.pop();
            const int height = active.empty() ? 0 : active.top().first;
            if (skyline.empty() || skyline.back()[1] != height) skyline.push_back({x, height});
        }
        return skyline;
    }
};
