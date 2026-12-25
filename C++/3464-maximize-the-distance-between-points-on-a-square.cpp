// Time: O(n * k * log s) for side s
// Space: O(n)
// Topic: Binary Search, Greedy, Two Pointers, Geometry
class Solution {
public:
    int maxDistance(int side, vector<vector<int>>& points, int k) {
        const long long around = 4LL * side;
        const int n = points.size();
        // Positions along the border, going round twice.
        vector<long long> at;
        for (const auto& p : points) {
            const long long x = p[0], y = p[1];
            at.push_back(x == 0 || y == side ? x + y : around - x - y);
        }
        sort(at.begin(), at.end());
        for (int i = 0; i < n; ++i) at.push_back(at[i] + around);
        // With at least four points no answer exceeds the side, where both distances agree.
        const auto possible = [&](int distance) {
            vector<int> next(2 * n + 1, 2 * n);
            for (int i = 0, j = 0; i < 2 * n; ++i) {
                while (j < 2 * n && at[j] < at[i] + distance) ++j;
                next[i] = j;
            }
            for (int start = 0; start < n; ++start) {
                int last = start;
                for (int step = 1; step < k; ++step) last = next[last];
                if (last < 2 * n && at[last] + distance <= at[start] + around) return true;
            }
            return false;
        };
        int low = 1, high = side;
        while (low < high) {
            const int middle = low + (high - low + 1) / 2;
            if (possible(middle)) low = middle;
            else high = middle - 1;
        }
        return low;
    }
};
