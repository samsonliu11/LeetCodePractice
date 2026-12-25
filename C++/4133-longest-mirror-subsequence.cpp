// Time: O(n^2 * s / w) for sum range s and word size w
// Space: O(n^2 * s / w)
// Topic: Dynamic Programming, Bitset, Prefix Sum
class Solution {
public:
    int longestMirrorSubsequence(vector<int>& nums) {
        const int n = nums.size();
        const auto before = sums(nums), after = sums(vector<int>(nums.rbegin(), nums.rend()));
        int best = 1;
        for (int size = 1; 2 * size <= n; ++size) {
            for (int border = size; border + size <= n; ++border) {
                const Sums& left = before[border][size];
                if ((left & after[n - border][size]).any()) best = max(best, 2 * size);
                // The number right after the border can be the ignored middle.
                if (border + size < n && (left & after[n - border - 1][size]).any()) best = max(best, 2 * size + 1);
            }
        }
        return best;
    }

private:
    using Sums = bitset<1001>;

    // Entry [i][c]: sums, shifted by 500, of c numbers among the first i.
    static vector<vector<Sums>> sums(const vector<int>& nums) {
        const int half = nums.size() / 2;
        vector<Sums> now(half + 1);
        now[0].set(500);
        vector<vector<Sums>> result{now};
        for (const int x : nums) {
            for (int c = half; c > 0; --c) now[c] |= x >= 0 ? now[c - 1] << x : now[c - 1] >> -x;
            result.push_back(now);
        }
        return result;
    }
};
