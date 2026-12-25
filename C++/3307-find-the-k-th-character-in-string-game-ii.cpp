// Time: O(log k)
// Space: O(1)
// Topic: Bit Manipulation, Recursion, Math
class Solution {
public:
    char kthCharacter(long long k, vector<int>& operations) {
        const long long index = k - 1;
        int shift = 0;
        // Bit i tells whether the character was copied by operation i.
        for (int i = 0; index >> i; ++i) shift += (index >> i & 1) * operations[i];
        return static_cast<char>('a' + shift % 26);
    }
};
