// Time: O(n)
// Space: O(1)
// Topic: Dynamic Programming, Arrays
class Solution {
public:
    int longestAlternating(vector<int>& nums) {
        const int n = nums.size();
        // intact[s], joined[s]: longest stretch ending here without or with a removal;
        // s = 1 if its last step rises. A single number fits both.
        array<int, 2> intact{1, 1}, joined{1, 1}, skipped{0, 0};
        int best = 1;
        for (int i = 1; i < n; ++i) {
            array<int, 2> nextIntact{1, 1}, nextJoined{1, 1};
            if (nums[i] != nums[i - 1]) {
                const int up = nums[i] > nums[i - 1];
                nextIntact[up] = intact[!up] + 1;
                nextJoined[up] = joined[!up] + 1;
            }
            // Remove nums[i - 1] and continue from nums[i - 2].
            if (i > 1 && nums[i] != nums[i - 2]) {
                const int up = nums[i] > nums[i - 2];
                nextJoined[up] = max(nextJoined[up], skipped[!up] + 1);
            }
            skipped = intact;
            intact = nextIntact;
            joined = nextJoined;
            best = max({best, intact[0], intact[1], joined[0], joined[1]});
        }
        return best;
    }
};
