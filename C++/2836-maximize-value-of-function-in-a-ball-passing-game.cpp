// Time: O(n log k)
// Space: O(n)
// Topic: Binary Lifting, Dynamic Programming, Graph
class Solution {
public:
    long long getMaxFunctionValue(vector<int>& receiver, long long k) {
        const int n = receiver.size();
        // jump and gain describe 2^b passes; gain sums the players who throw the ball.
        vector<int> jump(receiver), at(n);
        vector<long long> gain(n), score(n);
        iota(gain.begin(), gain.end(), 0);
        iota(at.begin(), at.end(), 0);
        for (; k; k >>= 1) {
            if (k & 1) {
                for (int i = 0; i < n; ++i) {
                    score[i] += gain[at[i]];
                    at[i] = jump[at[i]];
                }
            }
            vector<int> further(n);
            vector<long long> more(n);
            for (int i = 0; i < n; ++i) {
                further[i] = jump[jump[i]];
                more[i] = gain[i] + gain[jump[i]];
            }
            jump.swap(further);
            gain.swap(more);
        }
        long long best = 0;
        for (int i = 0; i < n; ++i) best = max(best, score[i] + at[i]);
        return best;
    }
};
