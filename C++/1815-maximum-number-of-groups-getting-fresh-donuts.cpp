// Time: O(s * b) for batch size b and s states of leftover counts
// Space: O(s)
// Topic: Dynamic Programming, Memoization
class Solution {
public:
    int maxHappyGroups(int batchSize, vector<int>& groups) {
        vector<int> count(batchSize);
        for (int group : groups) ++count[group % batchSize];
        // Whole batches please everyone, and complementary remainders can always go together.
        int happy = count[0];
        count[0] = 0;
        for (int r = 1; 2 * r <= batchSize; ++r) {
            const int other = batchSize - r;
            const int pairs = r == other ? count[r] / 2 : min(count[r], count[other]);
            count[r] -= pairs;
            count[other] -= pairs;
            happy += pairs;
        }

        // The donuts already served are determined by the groups that are left.
        unordered_map<long long, int> known;
        const function<int(int)> best = [&](int served) {
            long long key = 0;
            for (int left : count) key = key * 31 + left;
            if (key == 0) return 0;
            const auto found = known.find(key);
            if (found != known.end()) return found->second;
            int most = 0;
            for (int r = 1; r < batchSize; ++r) {
                if (count[r] == 0) continue;
                --count[r];
                most = max(most, best((served + r) % batchSize));
                ++count[r];
            }
            return known[key] = most + (served == 0);
        };
        return happy + best(0);
    }
};
