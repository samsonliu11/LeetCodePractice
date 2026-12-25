// Time: O(n)
// Space: O(1)
// Topic: Greedy, Math
class Solution {
public:
    long long minimumMoney(vector<vector<int>>& transactions) {
        long long losses = 0;
        int last = 0;
        for (const auto& transaction : transactions) {
            losses += max(transaction[0] - transaction[1], 0);
            // Worst case: this one comes right after every other loss.
            last = max(last, min(transaction[0], transaction[1]));
        }
        return losses + last;
    }
};
