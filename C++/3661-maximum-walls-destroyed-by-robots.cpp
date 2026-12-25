// Time: O((n + m) log(n + m)) for m walls
// Space: O(n)
// Topic: Dynamic Programming, Sorting, Binary Search
class Solution {
public:
    int maxWalls(vector<int>& robots, vector<int>& distance, vector<int>& walls) {
        const int n = robots.size();
        vector<pair<int, int>> line(n);
        for (int i = 0; i < n; ++i) line[i] = {robots[i], distance[i]};
        sort(line.begin(), line.end());
        sort(walls.begin(), walls.end());
        // Walls at positions from low to high.
        const auto within = [&](int low, int high) {
            if (low > high) return 0;
            return static_cast<int>(upper_bound(walls.begin(), walls.end(), high) - lower_bound(walls.begin(), walls.end(), low));
        };
        // left, right: best count so far when the latest robot fires that way, without what lies right of it.
        int left = 0, right = 0;
        for (int i = 0; i < n; ++i) {
            const auto [at, range] = line[i];
            const int own = within(at, at);
            if (i == 0) {
                left = own + within(at - range, at - 1);
                right = own;
                continue;
            }
            const auto [previous, reach] = line[i - 1];
            const int gap = within(previous + 1, at - 1);
            const int fromLeft = within(previous + 1, min(previous + reach, at - 1));
            const int fromRight = within(max(at - range, previous + 1), at - 1);
            // Shots towards each other either overlap and clear the gap, or hit separate walls.
            const int nextLeft = own + max(left + fromRight, right + min(gap, fromLeft + fromRight));
            right = own + max(left, right + fromLeft);
            left = nextLeft;
        }
        const auto [at, range] = line.back();
        return max(left, right + within(at + 1, at + range));
    }
};
