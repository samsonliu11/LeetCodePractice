// Time: O(n)
// Space: O(n)
// Topic: Greedy, Sliding Window
class Solution {
public:
    int minKBitFlips(vector<int>& nums, int k) {
        const int n = nums.size();
        vector<char> flipped(n);
        int flips = 0;
        // Parity of the flips that cover the current position.
        bool covered = false;
        for (int i = 0; i < n; ++i) {
            if (i >= k) covered ^= flipped[i - k];
            // Only a flip starting here can still repair a zero.
            if ((nums[i] == 1) == covered) {
                if (i + k > n) return -1;
                flipped[i] = 1;
                covered = !covered;
                ++flips;
            }
        }
        return flips;
    }
};
