// Time: O(n)
// Space: O(1)
// Topic: Geometry, Array
class Solution {
public:
    bool isSelfCrossing(vector<int>& distance) {
        const auto& d = distance;
        for (size_t i = 3; i < d.size(); ++i) {
            // The first contact of move i is always with move i - 3, i - 4 or i - 5.
            if (d[i] >= d[i - 2] && d[i - 1] <= d[i - 3]) return true;
            if (i >= 4 && d[i - 1] == d[i - 3] && d[i] + d[i - 4] >= d[i - 2]) return true;
            if (i >= 5 && d[i - 2] >= d[i - 4] && d[i - 1] <= d[i - 3] && d[i] + d[i - 4] >= d[i - 2] &&
                d[i - 1] + d[i - 5] >= d[i - 3]) {
                return true;
            }
        }
        return false;
    }
};
