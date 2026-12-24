// Time: O(n^3)
// Space: O(1)
// Topic: Geometry, Enumeration
class Solution {
public:
    int numPoints(vector<vector<int>>& darts, int r) {
        const int n = darts.size();
        const long long diameter2 = 4LL * r * r;
        int best = 1;
        // An optimal board can be moved until two of its darts lie on the rim.
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                const long long ux = darts[j][0] - darts[i][0], uy = darts[j][1] - darts[i][1];
                const long long chord2 = ux * ux + uy * uy;
                if (i == j || chord2 > diameter2) continue;
                // Ordered pairs cover both centers: always the one left of the vector i -> j.
                int inside = 0;
                for (int k = 0; k < n; ++k) {
                    const long long qx = darts[k][0] - darts[i][0], qy = darts[k][1] - darts[i][1];
                    const long long distance2 = qx * qx + qy * qy;
                    if (distance2 > diameter2) continue;
                    const long long excess = distance2 - (qx * ux + qy * uy), lift = ux * qy - uy * qx;
                    inside += withinRoot(excess, lift, diameter2 - chord2, chord2);
                }
                best = max(best, inside);
            }
        }
        return best;
    }

private:
    // Exact integer test of a <= b * sqrt(p / q), avoiding any floating-point tolerance.
    static bool withinRoot(long long a, long long b, long long p, long long q) {
        const __int128 left = static_cast<__int128>(a) * a * q, right = static_cast<__int128>(b) * b * p;
        if (a <= 0) return b >= 0 || left >= right;
        return b > 0 && left <= right;
    }
};
