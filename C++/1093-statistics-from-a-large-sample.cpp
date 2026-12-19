// Time: O(V), V = 256
// Space: O(1)
// Topic: Mathematical Algorithms

class Solution {
public:
    vector<double> sampleStats(vector<int>& count) {
        long long total = 0, sum = 0;
        int lo = -1, hi = -1, mode = 0;
        for (int v = 0; v < 256; ++v) {
            if (!count[v]) continue;
            if (lo < 0) lo = v;
            hi = v;
            total += count[v];
            sum += 1LL * v * count[v];
            if (count[v] > count[mode]) mode = v;
        }
        // The median averages the values at 1-based ranks floor((t+1)/2) and floor(t/2)+1.
        auto kth = [&](long long rank) {
            long long seen = 0;
            for (int v = 0; v < 256; ++v) {
                seen += count[v];
                if (seen >= rank) return v;
            }
            return hi;
        };
        const double median = (kth((total + 1) / 2) + kth(total / 2 + 1)) / 2.0;
        return {static_cast<double>(lo), static_cast<double>(hi), static_cast<double>(sum) / total, median,
                static_cast<double>(mode)};
    }
};
