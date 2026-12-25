// Time: O(n + v log v) for values up to v
// Space: O(v)
// Topic: Number Theory, Mobius Function, Counting
class Solution {
public:
    int maxScore(vector<int>& nums, int maxVal) {
        const int top = max(maxVal, *max_element(nums.begin(), nums.end()));
        vector<int> count(top + 1), mobius(top + 1), coprime(top + 1);
        for (const int x : nums) ++count[x];
        mobius[1] = 1;
        for (int d = 1; d <= top; ++d) {
            int multiples = 0;
            for (int m = d; m <= top; m += d) {
                multiples += count[m];
                if (m > d) mobius[m] -= mobius[d];
            }
            for (int m = d; m <= top; m += d) coprime[m] += mobius[d] * multiples;
        }
        int best = INT_MIN;
        for (int value = 1; value <= top; ++value) {
            // All others that share a factor with the selected value are changed to 1.
            const int sharing = static_cast<int>(nums.size()) - coprime[value];
            if (count[value]) best = max(best, value - sharing + (value > 1));
            // Otherwise one element turns into the value, if possible one of those.
            if (value <= maxVal) best = max(best, value - max(sharing, 1));
        }
        return best;
    }
};
