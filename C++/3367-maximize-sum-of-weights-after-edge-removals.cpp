// Time: O(n log n)
// Space: O(n)
// Topic: Tree, Dynamic Programming, Greedy, Sorting
class Solution {
public:
    long long maximizeSumOfWeights(vector<vector<int>>& edges, int k) {
        const int n = edges.size() + 1;
        // Neighbours of v are stored in near[from[v]] up to near[from[v + 1]].
        vector<int> from(n + 2);
        for (const auto& edge : edges) ++from[edge[0] + 2], ++from[edge[1] + 2];
        partial_sum(from.begin(), from.end(), from.begin());
        vector<pair<int, int>> near(2 * edges.size());
        for (const auto& edge : edges) {
            near[from[edge[0] + 1]++] = {edge[1], edge[2]};
            near[from[edge[1] + 1]++] = {edge[0], edge[2]};
        }
        // Breadth-first order puts the children of place i at places first[i] to first[i + 1].
        vector<int> order{0}, parent{-1}, weight{0}, first(n + 1);
        for (int i = 0; i < n; ++i) {
            first[i] = order.size();
            const int v = order[i], above = i ? order[parent[i]] : -1;
            for (int at = from[v]; at < from[v + 1]; ++at) {
                if (near[at].first == above) continue;
                order.push_back(near[at].first);
                parent.push_back(i);
                weight.push_back(near[at].second);
            }
        }
        first[n] = n;
        // open: best subtree sum with up to k child edges; the parent edge costs one of them.
        vector<long long> open(n), gain(n);
        for (int i = n - 1; i >= 0; --i) {
            const auto begin = gain.begin() + first[i], end = gain.begin() + first[i + 1];
            sort(begin, end, greater<>());
            const int kept = min<int>(k, end - begin);
            open[i] = accumulate(begin, begin + kept, open[i]);
            if (i == 0) break;
            open[parent[i]] += open[i];
            // Edges that are not worth their place count as zero.
            gain[i] = max(weight[i] - (kept == k ? begin[k - 1] : 0), 0LL);
        }
        return open[0];
    }
};
