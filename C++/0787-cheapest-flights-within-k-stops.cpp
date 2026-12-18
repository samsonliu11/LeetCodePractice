// Time: O(k * (n + m))
// Space: O(n)
// Topic: Shortest Path

class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        const int INF = INT_MAX / 2;
        vector<int> dist(n, INF);
        dist[src] = 0;
        // Round r relaxes from the previous round only, so paths use at most r edges.
        for (int round = 0; round <= k; ++round) {
            vector<int> next = dist;
            for (const auto& f : flights)
                if (dist[f[0]] < INF) next[f[1]] = min(next[f[1]], dist[f[0]] + f[2]);
            dist.swap(next);
        }
        return dist[dst] >= INF ? -1 : dist[dst];
    }
};
