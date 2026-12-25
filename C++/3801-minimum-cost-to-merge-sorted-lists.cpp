// Time: O(3^n + 2^n * s) for s elements in total
// Space: O(2^n + s)
// Topic: Dynamic Programming, Bitmask, Sorting
class Solution {
public:
    long long minMergeCost(vector<vector<int>>& lists) {
        const int n = lists.size(), full = 1 << n;
        vector<pair<int, int>> items;
        vector<int> length(full);
        for (int i = 0; i < n; ++i) {
            for (const int x : lists[i]) items.emplace_back(x, i);
            for (int mask = 0; mask < full; ++mask) length[mask] += mask >> i & 1 ? lists[i].size() : 0;
        }
        sort(items.begin(), items.end());
        vector<long long> median(full), best(full, LLONG_MAX);
        for (int mask = 1; mask < full; ++mask) {
            // The left middle element of the merged list.
            int skip = (length[mask] - 1) / 2;
            for (const auto& [x, owner] : items) {
                if (!(mask >> owner & 1) || skip--) continue;
                median[mask] = x;
                break;
            }
            if (!(mask & (mask - 1))) {
                best[mask] = 0;
                continue;
            }
            for (int part = (mask - 1) & mask; part > (mask ^ part); part = (part - 1) & mask) {
                const int rest = mask ^ part;
                best[mask] = min(best[mask], best[part] + best[rest] + abs(median[part] - median[rest]));
            }
            best[mask] += length[mask];
        }
        return best[full - 1];
    }
};
