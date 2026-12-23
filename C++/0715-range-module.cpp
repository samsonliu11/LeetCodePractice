// Time: O(log n) amortized per addRange/removeRange, O(log n) per queryRange
// Space: O(n)
// Topic: Ordered Map, Intervals
class RangeModule {
public:
    RangeModule() {}

    void addRange(int left, int right) {
        auto it = ranges_.upper_bound(left);
        // A predecessor ending exactly at left is merged as well.
        if (it != ranges_.begin() && prev(it)->second >= left) --it;
        while (it != ranges_.end() && it->first <= right) {
            left = min(left, it->first);
            right = max(right, it->second);
            it = ranges_.erase(it);
        }
        ranges_.emplace_hint(it, left, right);
    }

    bool queryRange(int left, int right) {
        const auto it = ranges_.upper_bound(left);
        return it != ranges_.begin() && prev(it)->second >= right;
    }

    void removeRange(int left, int right) {
        auto it = ranges_.upper_bound(left);
        if (it != ranges_.begin() && prev(it)->second > left) --it;
        while (it != ranges_.end() && it->first < right) {
            const auto [start, end] = *it;
            it = ranges_.erase(it);
            if (start < left) ranges_.emplace_hint(it, start, left);
            if (end > right) it = ranges_.emplace_hint(it, right, end);
        }
    }

private:
    // Disjoint, non-adjacent half-open ranges keyed by start.
    map<int, int> ranges_;
};
