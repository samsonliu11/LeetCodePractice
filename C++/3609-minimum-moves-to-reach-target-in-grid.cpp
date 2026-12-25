// Time: O(log(tx + ty))
// Space: O(1)
// Topic: Math, Greedy
class Solution {
public:
    int minMoves(int sx, int sy, int tx, int ty) {
        int moves = 0;
        // Walk back from the target: the larger coordinate was the last to grow.
        while (tx != sx || ty != sy) {
            if (tx < sx || ty < sy) return -1;
            if (tx == ty) {
                // Only a zero coordinate can have grown to equality.
                (sx == 0 ? tx : ty) = 0;
            } else {
                int& larger = tx > ty ? tx : ty;
                const int smaller = min(tx, ty);
                if (larger < 2LL * smaller) larger -= smaller;
                else if (larger % 2 == 0) larger /= 2;
                else return -1;
            }
            ++moves;
        }
        return moves;
    }
};
