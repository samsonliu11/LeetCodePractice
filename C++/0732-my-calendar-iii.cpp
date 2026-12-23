// Time: O(log n + s) per book for s boundaries inside the interval
// Space: O(n)
// Topic: Ordered Map, Intervals
class MyCalendarThree {
public:
    MyCalendarThree() {}

    int book(int startTime, int endTime) {
        const auto first = splitAt(startTime);
        const auto last = splitAt(endTime);
        for (auto it = first; it != last; ++it) busiest_ = max(busiest_, ++it->second);
        return busiest_;
    }

private:
    map<int, int>::iterator splitAt(int time) {
        const auto after = depth_.upper_bound(time);
        const auto segment = prev(after);
        if (segment->first == time) return segment;
        return depth_.emplace_hint(after, time, segment->second);
    }

    // Each key starts a segment of constant overlap reaching to the next key.
    map<int, int> depth_{{INT_MIN, 0}};
    int busiest_ = 0;
};
