// Time: O(n log(m * p)) for maximum point p
// Space: O(1)
// Topic: Binary Search, Greedy
class Solution {
public:
    long long maxScore(vector<int>& points, int m) {
        const int n = points.size();
        const auto reachable = [&](long long score) {
            // ready: visits game i already received while serving game i - 1.
            long long moves = 0, ready = 0;
            for (int i = 0; i < n; ++i) {
                const long long missing = (score + points[i] - 1) / points[i] - ready;
                if (missing > 0) {
                    // Enter once, then go to the next game and back for every further visit.
                    moves += 2 * missing - 1;
                    ready = missing - 1;
                } else {
                    moves += i + 1 < n;
                    ready = 0;
                }
                if (moves > m) return false;
            }
            return true;
        };
        long long low = 0, high = static_cast<long long>(m) * points[0];
        while (low < high) {
            const long long score = (low + high + 1) / 2;
            if (reachable(score)) low = score;
            else high = score - 1;
        }
        return low;
    }
};
