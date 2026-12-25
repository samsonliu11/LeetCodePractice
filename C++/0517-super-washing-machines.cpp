// Time: O(n)
// Space: O(1)
// Topic: Greedy, Prefix Sum
class Solution {
public:
    int findMinMoves(vector<int>& machines) {
        const int n = machines.size();
        const int total = accumulate(machines.begin(), machines.end(), 0);
        if (total % n != 0) return -1;
        int moves = 0, flow = 0;
        for (int dresses : machines) {
            const int surplus = dresses - total / n;
            // |flow| dresses must cross each boundary, one per move, and a machine
            // sheds its surplus one dress at a time even when it feeds both sides.
            flow += surplus;
            moves = max({moves, abs(flow), surplus});
        }
        return moves;
    }
};
