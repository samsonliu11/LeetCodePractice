// Time: O(n)
// Space: O(1)
// Topic: Combinatorics, Counting, String
class Solution {
public:
    int numberOfWays(string corridor) {
        constexpr int kMod = 1'000'000'007;
        long long ways = 1;
        int seats = 0, last = 0;
        for (int i = 0; i < static_cast<int>(corridor.size()); ++i) {
            if (corridor[i] != 'S') continue;
            ++seats;
            // A new pair begins: the divider goes anywhere after the previous seat.
            if (seats > 2 && seats % 2) ways = ways * (i - last) % kMod;
            last = i;
        }
        return seats && seats % 2 == 0 ? static_cast<int>(ways) : 0;
    }
};
