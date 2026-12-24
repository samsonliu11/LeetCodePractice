// Time: O(2^m + n) for m requests
// Space: O(n)
// Topic: Bitmask, Enumeration
class Solution {
public:
    int maximumRequests(int n, vector<vector<int>>& requests) {
        const unsigned total = 1u << requests.size();
        vector<int> net(n);
        int unbalanced = 0, chosen = 0, best = 0;
        const auto shift = [&](int building, int delta) {
            unbalanced -= net[building] != 0;
            net[building] += delta;
            unbalanced += net[building] != 0;
        };
        // Gray-code order toggles one request per step, visiting every subset once.
        unsigned subset = 0;
        for (unsigned step = 1; step < total; ++step) {
            int request = 0;
            while (!(step >> request & 1)) ++request;
            subset ^= 1u << request;
            const int delta = subset >> request & 1 ? 1 : -1;
            shift(requests[request][0], -delta);
            shift(requests[request][1], delta);
            chosen += delta;
            if (unbalanced == 0) best = max(best, chosen);
        }
        return best;
    }
};
