// Time: O(1)
// Space: O(1)
// Topic: Computational Geometry

class Solution {
public:
    bool validSquare(vector<int>& p1, vector<int>& p2, vector<int>& p3, vector<int>& p4) {
        const array<const vector<int>*, 4> pts = {&p1, &p2, &p3, &p4};
        array<long long, 6> dist{};
        int idx = 0;
        for (int i = 0; i < 4; ++i) {
            for (int j = i + 1; j < 4; ++j) {
                const long long dx = (*pts[i])[0] - (*pts[j])[0];
                const long long dy = (*pts[i])[1] - (*pts[j])[1];
                dist[idx++] = dx * dx + dy * dy;
            }
        }
        sort(dist.begin(), dist.end());
        // Four equal sides plus two equal diagonals of twice the squared side define a square.
        return dist[0] > 0 && dist[0] == dist[3] && dist[4] == dist[5] && dist[4] == 2 * dist[0];
    }
};
