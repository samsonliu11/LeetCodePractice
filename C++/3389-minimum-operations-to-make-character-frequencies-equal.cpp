// Time: O(a * n) for alphabet size a
// Space: O(1)
// Topic: Dynamic Programming, Greedy, Counting, String
class Solution {
public:
    int makeStringGood(string s) {
        array<int, 26> count{};
        for (const char c : s) ++count[c - 'a'];
        int best = s.size();
        for (int target = 1; target <= *max_element(count.begin(), count.end()); ++target) {
            // Least cost when the last letter ends with 0 copies, or with target copies.
            int none = 0, full = 0, spareNone = 0, spareFull = 0;
            for (const int have : count) {
                const int missing = max(target - have, 0), surplus = max(have - target, 0);
                // A shifted surplus letter saves one of its deletion and the insertion here.
                const int nextFull = surplus + missing + min(none - min(spareNone, missing), full - min(spareFull, missing));
                none = min(none, full) + have;
                full = nextFull;
                spareNone = have;
                spareFull = surplus;
            }
            best = min({best, none, full});
        }
        return best;
    }
};
