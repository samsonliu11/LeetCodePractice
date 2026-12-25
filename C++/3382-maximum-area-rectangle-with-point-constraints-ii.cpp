// Time: O(n log n)
// Space: O(n)
// Topic: Segment Tree, Sorting, Geometry, Sweep Line
class Solution {
public:
    long long maxRectangleArea(vector<int>& xCoord, vector<int>& yCoord) {
        const int n = xCoord.size();
        vector<int> heights(yCoord);
        sort(heights.begin(), heights.end());
        heights.erase(unique(heights.begin(), heights.end()), heights.end());
        vector<pair<int, int>> points(n);
        for (int i = 0; i < n; ++i) {
            const int level = lower_bound(heights.begin(), heights.end(), yCoord[i]) - heights.begin();
            points[i] = {xCoord[i], level};
        }
        sort(points.begin(), points.end());
        // latest: segment tree of the last x seen at each height.
        const int size = heights.size();
        vector<int> latest(2 * size, -1);
        const auto newest = [&](int from, int to) {
            int result = -1;
            for (from += size, to += size; from < to; from /= 2, to /= 2) {
                if (from % 2) result = max(result, latest[from++]);
                if (to % 2) result = max(result, latest[--to]);
            }
            return result;
        };
        long long best = -1;
        for (int begin = 0, end = 0; begin < n; begin = end) {
            const int x = points[begin].first;
            while (end < n && points[end].first == x) ++end;
            for (int i = begin + 1; i < end; ++i) {
                const int low = points[i - 1].second, high = points[i].second, left = latest[size + low];
                // Points strictly between the two heights must all lie left of the other side.
                if (left < 0 || latest[size + high] != left || newest(low + 1, high) >= left) continue;
                best = max(best, static_cast<long long>(x - left) * (heights[high] - heights[low]));
            }
            for (int i = begin; i < end; ++i) {
                for (int node = size + points[i].second; node > 0; node /= 2) latest[node] = x;
            }
        }
        return best;
    }
};
