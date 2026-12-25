// Time: O(t log t) for target t
// Space: O(t)
// Topic: Dynamic Programming, Math
class Solution {
public:
    int racecar(int target) {
        // fewest[d]: instructions to cover distance d, starting at speed 1 in its direction.
        vector<int> fewest(target + 1);
        for (int distance = 1; distance <= target; ++distance) {
            int bits = 1;
            while ((1 << bits) - 1 < distance) ++bits;
            const int reach = (1 << bits) - 1;
            if (reach == distance) {
                fewest[distance] = bits;
                continue;
            }
            // Pass the target with `bits` accelerations and turn around once.
            int best = bits + 1 + fewest[reach - distance];
            // Or stop short, go back for `back` accelerations, and turn again.
            const int left = distance - ((1 << (bits - 1)) - 1);
            for (int back = 0; back < bits - 1; ++back) {
                best = min(best, bits - 1 + 1 + back + 1 + fewest[left + (1 << back) - 1]);
            }
            fewest[distance] = best;
        }
        return fewest[target];
    }
};
