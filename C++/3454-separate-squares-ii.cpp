// Time: O(n log n)
// Space: O(n)
// Topic: Segment Tree, Sweep Line, Geometry
class Solution {
public:
    double separateSquares(vector<vector<int>>& squares) {
        vector<int> xs;
        vector<array<int, 4>> events;
        for (const auto& s : squares) {
            xs.push_back(s[0]);
            xs.push_back(s[0] + s[2]);
            events.push_back({s[1], 1, s[0], s[0] + s[2]});
            events.push_back({s[1] + s[2], -1, s[0], s[0] + s[2]});
        }
        sort(xs.begin(), xs.end());
        xs.erase(unique(xs.begin(), xs.end()), xs.end());
        sort(events.begin(), events.end());
        Cover cover(xs);
        // strips: lower border and covered width, constant up to the next strip.
        vector<pair<int, long long>> strips;
        long long area = 0;
        for (const auto& [y, change, left, right] : events) {
            if (!strips.empty()) area += strips.back().second * (y - strips.back().first);
            cover.add(left, right, change);
            strips.emplace_back(y, cover.width());
        }
        long long below = 0;
        for (size_t i = 0; i + 1 < strips.size(); ++i) {
            const auto [y, width] = strips[i];
            const long long part = width * (strips[i + 1].first - y);
            if (2 * (below + part) >= area && part > 0) return y + (area / 2.0 - below) / width;
            below += part;
        }
        return strips.back().first;
    }

private:
    // Total length covered by the active intervals.
    class Cover {
    public:
        explicit Cover(const vector<int>& borders)
            : borders_(borders), count_(4 * borders.size()), length_(4 * borders.size()) {}

        void add(int left, int right, int change) { add(1, 0, borders_.size() - 1, left, right, change); }
        int width() const { return length_[1]; }

    private:
        void add(int node, int low, int high, int left, int right, int change) {
            if (right <= borders_[low] || borders_[high] <= left) return;
            if (left <= borders_[low] && borders_[high] <= right) {
                count_[node] += change;
            } else {
                const int middle = (low + high) / 2;
                add(2 * node, low, middle, left, right, change);
                add(2 * node + 1, middle, high, left, right, change);
            }
            if (count_[node]) length_[node] = borders_[high] - borders_[low];
            else length_[node] = high - low > 1 ? length_[2 * node] + length_[2 * node + 1] : 0;
        }

        const vector<int>& borders_;
        vector<int> count_, length_;
    };
};
