// Time: O(n^2)
// Space: O(n)
// Topic: Math, Combinatorics
class Solution {
public:
    string getPermutation(int n, int k) {
        string digits = "123456789", permutation;
        int block = 1;
        for (int i = 2; i <= n; ++i) block *= i;
        --k;
        for (int left = n; left > 0; --left) {
            // Each choice of the next digit heads a block of (left - 1)! permutations.
            block /= left;
            permutation += digits[k / block];
            digits.erase(k / block, 1);
            k %= block;
        }
        return permutation;
    }
};
