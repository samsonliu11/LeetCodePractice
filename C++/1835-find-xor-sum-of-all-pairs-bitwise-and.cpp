// Time: O(m + n)
// Space: O(1)
// Topic: Bit Manipulation, Math
class Solution {
public:
    int getXORSum(vector<int>& arr1, vector<int>& arr2) {
        // AND distributes over XOR, so the double sum factors into two single ones.
        const auto total = [](const vector<int>& arr) {
            return accumulate(arr.begin(), arr.end(), 0, bit_xor<int>());
        };
        return total(arr1) & total(arr2);
    }
};
