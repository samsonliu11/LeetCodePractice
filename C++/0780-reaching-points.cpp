// Time: O(log(max(tx, ty)))
// Space: O(1)
// Topic: Math, Number Theory
class Solution {
public:
    bool reachingPoints(int sx, int sy, int tx, int ty) {
        // The larger coordinate was the last one to grow, so the way back is unique.
        while (tx > sx && ty > sy) {
            if (tx > ty) {
                tx %= ty;
            } else {
                ty %= tx;
            }
        }
        // One coordinate has settled; the other must be a whole number of steps away.
        return (tx == sx && ty >= sy && (ty - sy) % sx == 0) ||
               (ty == sy && tx >= sx && (tx - sx) % sy == 0);
    }
};
