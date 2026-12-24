// Time: O(n^2 + b * 2^b) for b-bit values
// Space: O(2^b)
// Topic: Bitmask, Dynamic Programming, Counting
class Solution {
public:
    int countTriplets(vector<int>& nums) {
        constexpr int kBits = 16, kFull = (1 << kBits) - 1;
        // Pair counts first, then counts over all submasks of the index.
        vector<int> pairs(1 << kBits);
        for (int a : nums) {
            for (int b : nums) ++pairs[a & b];
        }
        for (int bit = 0; bit < kBits; ++bit) {
            for (int mask = 0; mask <= kFull; ++mask) {
                if (mask >> bit & 1) pairs[mask] += pairs[mask ^ 1 << bit];
            }
        }
        int triples = 0;
        // A pair completes c exactly when its AND lies inside the complement of c.
        for (int c : nums) triples += pairs[kFull ^ c];
        return triples;
    }
};
