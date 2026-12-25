// Time: O(m^2) for m requests
// Space: O(m)
// Topic: Dynamic Programming, Intervals, Sorting
class Solution {
public:
    long long elevatorRequests(int, int start, vector<int>& requests) {
        vector<long long> stops(requests.begin(), requests.end());
        const bool extra = find(stops.begin(), stops.end(), start) == stops.end();
        if (extra) stops.push_back(start);
        sort(stops.begin(), stops.end());
        const int m = stops.size(), origin = lower_bound(stops.begin(), stops.end(), start) - stops.begin();
        constexpr long long kFar = 1e18;
        // low[l], high[l]: least penalty with l..l + size - 1 served, standing at its lower or upper end.
        vector<long long> low(m, kFar), high(m, kFar);
        low[origin] = high[origin] = 0;
        for (int size = 1; size < m; ++size) {
            // Every open request pays for each floor travelled.
            const long long open = m - size;
            vector<long long> nextLow(m, kFar), nextHigh(m, kFar);
            for (int l = max(0, origin - size + 1); l <= origin && l + size <= m; ++l) {
                const int r = l + size - 1;
                if (l > 0) {
                    const long long down = stops[l - 1];
                    nextLow[l - 1] = min(low[l] + (stops[l] - down) * open, high[l] + (stops[r] - down) * open);
                }
                if (r + 1 < m) {
                    const long long up = stops[r + 1];
                    nextHigh[l] = min(low[l] + (up - stops[l]) * open, high[l] + (up - stops[r]) * open);
                }
            }
            low.swap(nextLow);
            high.swap(nextHigh);
        }
        return min(low[0], high[0]);
    }
};
