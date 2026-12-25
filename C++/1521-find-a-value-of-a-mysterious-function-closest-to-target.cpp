// Time: O(n log v) for largest value v
// Space: O(log v)
// Topic: Bit Manipulation, Array
class Solution {
public:
    int closestToTarget(vector<int>& arr, int target) {
        int best = INT_MAX;
        // Distinct ANDs of the subarrays ending here; each one strictly drops bits of the previous.
        vector<int> values;
        for (int num : arr) {
            vector<int> next{num};
            for (int value : values) {
                if ((value & num) != next.back()) next.push_back(value & num);
            }
            values.swap(next);
            for (int value : values) best = min(best, abs(value - target));
        }
        return best;
    }
};
