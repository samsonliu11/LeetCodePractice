// Time: O(n log n)
// Space: O(1) beyond sorting
// Topic: Dynamic Programming, Sorting, Greedy
class Solution {
public:
    int maxSelectedElements(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        // Longest runs ending at the values last - 1, last and last + 1.
        int below = 0, same = 0, above = 0, best = 0, last = nums[0];
        for (const int x : nums) {
            for (; last < x && (below || same || above); ++last) {
                below = same;
                same = above;
                above = 0;
            }
            last = x;
            // Raise x behind a run ending at x, or keep it behind one ending at x - 1.
            above = same + 1;
            same = below + 1;
            best = max({best, above, same});
        }
        return best;
    }
};
