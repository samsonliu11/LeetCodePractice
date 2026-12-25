// Time: O(n log n)
// Space: O(n)
// Topic: Greedy, Sorting
class Solution {
public:
    long long putMarbles(vector<int>& weights, int k) {
        // The outermost marbles always count; a cut after i adds weights[i] + weights[i + 1].
        vector<int> cuts;
        for (size_t i = 1; i < weights.size(); ++i) cuts.push_back(weights[i - 1] + weights[i]);
        sort(cuts.begin(), cuts.end());
        long long difference = 0;
        for (int i = 0; i < k - 1; ++i) difference += cuts[cuts.size() - 1 - i] - cuts[i];
        return difference;
    }
};
