// Time: O(l * d) for l digits of n and d allowed digits
// Space: O(l)
// Topic: Math, Counting, String
class Solution {
public:
    int atMostNGivenDigitSet(vector<string>& digits, int n) {
        const string limit = to_string(n);
        const int size = digits.size();
        // Reading right to left, count holds the numbers of suffix length that are <= the suffix.
        int count = 1, power = 1, shorter = 0;
        for (int i = static_cast<int>(limit.size()) - 1; i >= 0; --i) {
            int below = 0;
            bool equal = false;
            for (const string& digit : digits) {
                below += digit[0] < limit[i];
                equal = equal || digit[0] == limit[i];
            }
            count = below * power + (equal ? count : 0);
            if (i > 0) {
                power *= size;
                shorter += power;
            }
        }
        return shorter + count;
    }
};
