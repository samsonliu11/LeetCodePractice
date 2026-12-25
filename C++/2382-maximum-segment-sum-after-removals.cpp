// Time: O(n)
// Space: O(n)
// Topic: Union-Find, Prefix Sum, Array
class Solution {
public:
    vector<long long> maximumSegmentSum(vector<int>& nums, vector<int>& removeQueries) {
        const int n = nums.size();
        vector<long long> prefix(n + 1), answer(n);
        for (int i = 0; i < n; ++i) prefix[i + 1] = prefix[i] + nums[i];
        // length[i + 1] is valid at both ends of every segment; zero marks a removed element.
        vector<int> length(n + 2);
        // Undo the removals; segments only grow, and so does the maximum.
        for (int q = n - 1; q > 0; --q) {
            const int i = removeQueries[q] + 1, left = i - length[i - 1], right = i + length[i + 1];
            length[left] = length[right] = right - left + 1;
            // Mark the joined element too, in case it lies strictly inside.
            length[i] = max(length[i], 1);
            answer[q - 1] = max(answer[q], prefix[right] - prefix[left - 1]);
        }
        return answer;
    }
};
