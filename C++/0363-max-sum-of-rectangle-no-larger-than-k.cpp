// Time: O(s^2 * t^2) worst case for shorter side s and longer side t, O(s^2 * t * log t) comparisons
// Space: O(m * n)
// Topic: Prefix Sum, Binary Search, Matrix
class Solution {
public:
    int maxSumSubmatrix(vector<vector<int>>& matrix, int k) {
        const bool wide = matrix.size() <= matrix[0].size();
        const int shorter = wide ? matrix.size() : matrix[0].size();
        const int longer = wide ? matrix[0].size() : matrix.size();
        int best = INT_MIN;
        vector<int> strip(longer);
        for (int first = 0; first < shorter; ++first) {
            fill(strip.begin(), strip.end(), 0);
            for (int last = first; last < shorter; ++last) {
                for (int i = 0; i < longer; ++i) strip[i] += wide ? matrix[last][i] : matrix[i][last];
                best = max(best, bestSegment(strip, k));
                if (best == k) return k;
            }
        }
        return best;
    }

private:
    static int bestSegment(const vector<int>& values, int k) {
        // Kadane's maximum settles the strip in linear time whenever it already fits.
        int ending = 0, maximum = INT_MIN;
        for (int value : values) {
            ending = max(ending, 0) + value;
            maximum = max(maximum, ending);
        }
        if (maximum <= k) return maximum;

        // Strips are short, so inserting into a sorted array beats a node-based set.
        vector<int> prefixes{0};
        prefixes.reserve(values.size() + 1);
        int prefix = 0, best = INT_MIN;
        for (int value : values) {
            prefix += value;
            const auto it = lower_bound(prefixes.begin(), prefixes.end(), prefix - k);
            if (it != prefixes.end()) best = max(best, prefix - *it);
            prefixes.insert(lower_bound(prefixes.begin(), prefixes.end(), prefix), prefix);
        }
        return best;
    }
};
