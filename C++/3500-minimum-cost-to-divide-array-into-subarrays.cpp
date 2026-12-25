// Time: O(n)
// Space: O(n)
// Topic: Dynamic Programming, Convex Hull Trick, Prefix Sum
class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        const int n = nums.size();
        const long long all = accumulate(cost.begin(), cost.end(), 0LL);
        // Starting a part after cost sum c adds k * (all - c): it raises the index of everything later.
        // Each start is a line in the prefix sum of nums: slope -c, height best + k * (all - c).
        struct Line {
            long long slope, height;
            long long at(long long x) const { return slope * x + height; }
        };
        deque<Line> hull;
        long long best = 0, sum = 0, spent = 0;
        for (int i = 0; i < n; ++i) {
            const Line line{-spent, best + k * (all - spent)};
            while (hull.size() > 1) {
                const Line &a = hull[hull.size() - 2], &b = hull.back();
                // b is never lowest once line overtakes a no later than b does.
                if ((line.height - a.height) * (a.slope - b.slope) > (b.height - a.height) * (a.slope - line.slope)) break;
                hull.pop_back();
            }
            hull.push_back(line);
            sum += nums[i];
            spent += cost[i];
            while (hull.size() > 1 && hull[1].at(sum) <= hull[0].at(sum)) hull.pop_front();
            best = hull[0].at(sum) + sum * spent;
        }
        return best;
    }
};
