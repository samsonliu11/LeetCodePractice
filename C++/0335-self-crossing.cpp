// Time: O(n)
// Space: O(1)
// Topic: Computational Geometry

class Solution {
public:
    bool isSelfCrossing(vector<int>& distance) {
        const vector<int>& d = distance;
        for (size_t i = 3; i < d.size(); ++i) {
            // Segment i hits segment i - 3.
            if (d[i] >= d[i - 2] && d[i - 1] <= d[i - 3]) return true;
            // Segment i touches segment i - 4 head-on.
            if (i >= 4 && d[i - 1] == d[i - 3] && d[i] + d[i - 4] >= d[i - 2]) return true;
            // Segment i crosses segment i - 5 from inside the spiral.
            if (i >= 5 && d[i - 2] >= d[i - 4] && d[i - 1] <= d[i - 3] &&
                d[i - 1] + d[i - 5] >= d[i - 3] && d[i] + d[i - 4] >= d[i - 2])
                return true;
        }
        return false;
    }
};
