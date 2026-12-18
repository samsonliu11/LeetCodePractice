// Time: O(m * (3^n + 2^n * n) * log(m * 2^n))
// Space: O(m * 2^n)
// Topic: Shortest Path

class Solution {
public:
    double minTime(int n, int k, int m, vector<int>& time, vector<double>& mul) {
        const int full = (1 << n) - 1;
        if (n > 1 && k == 1) return -1.0;
        vector<int> slowest(1 << n, 0), bits(1 << n, 0);
        for (int s = 1; s <= full; ++s) {
            const int low = __builtin_ctz(s);
            slowest[s] = max(slowest[s & (s - 1)], time[low]);
            bits[s] = bits[s & (s - 1)] + 1;
        }
        // State: (people at destination, stage, boat side); side 0 = base camp.
        auto id = [&](int mask, int stage, int side) { return ((mask * m) + stage) * 2 + side; };
        vector<double> dist((full + 1) * m * 2, 1e18);
        using Item = pair<double, int>;
        priority_queue<Item, vector<Item>, greater<Item>> heap;
        dist[id(0, 0, 0)] = 0.0;
        heap.push({0.0, id(0, 0, 0)});
        auto advance = [&](int stage, double d) {
            return (stage + static_cast<int>(floor(d + 1e-9)) % m) % m;
        };
        while (!heap.empty()) {
            auto [d, u] = heap.top();
            heap.pop();
            if (d > dist[u]) continue;
            const int side = u % 2, stage = (u / 2) % m, mask = u / 2 / m;
            if (mask == full) return d;
            auto relax = [&](int v, double nd) {
                if (nd < dist[v]) {
                    dist[v] = nd;
                    heap.push({nd, v});
                }
            };
            if (side == 0) {
                const int rest = full ^ mask;
                for (int sub = rest; sub; sub = (sub - 1) & rest) {
                    if (bits[sub] > k) continue;
                    const double cross = slowest[sub] * mul[stage];
                    relax(id(mask | sub, advance(stage, cross), 1), d + cross);
                }
            } else {
                for (int r = 0; r < n; ++r) {
                    if (!(mask >> r & 1)) continue;
                    const double back = time[r] * mul[stage];
                    relax(id(mask ^ (1 << r), advance(stage, back), 0), d + back);
                }
            }
        }
        return -1.0;
    }
};
