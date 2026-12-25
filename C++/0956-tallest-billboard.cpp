// Time: O(n * s) for total length s
// Space: O(s)
// Topic: Dynamic Programming
class Solution {
public:
    int tallestBillboard(vector<int>& rods) {
        const int total = accumulate(rods.begin(), rods.end(), 0);
        // shorter[d]: greatest height of the lower support when the two differ by d.
        vector<int> shorter(total + 1, -1);
        shorter[0] = 0;
        for (int rod : rods) {
            const vector<int> before(shorter);
            for (int gap = 0; gap <= total; ++gap) {
                if (before[gap] < 0) continue;
                if (gap + rod <= total) {
                    shorter[gap + rod] = max(shorter[gap + rod], before[gap]);
                }
                // On the lower side the rod closes the gap and may turn it around.
                int& other = shorter[abs(gap - rod)];
                other = max(other, before[gap] + min(gap, rod));
            }
        }
        return shorter[0];
    }
};
