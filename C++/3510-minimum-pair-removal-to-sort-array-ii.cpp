// Time: O(n log n)
// Space: O(n)
// Topic: Heap, Linked List, Simulation
class Solution {
public:
    int minimumPairRemoval(vector<int>& nums) {
        const int n = nums.size();
        // Blocks form a linked list and are named by their first index; n is the end marker.
        vector<long long> value(nums.begin(), nums.end());
        vector<int> next(n), previous(n);
        using Pair = pair<long long, int>;
        vector<Pair> pairs;
        int descents = 0;
        for (int i = 0; i < n; ++i) {
            next[i] = i + 1;
            previous[i] = i - 1;
            if (i + 1 == n) break;
            pairs.emplace_back(value[i] + value[i + 1], i);
            descents += value[i] > value[i + 1];
        }
        priority_queue<Pair, vector<Pair>, greater<>> pending(greater<>(), std::move(pairs));
        const auto falls = [&](int left) {
            return next[left] < n && value[left] > value[next[left]];
        };
        int merges = 0;
        while (descents) {
            const auto [sum, left] = pending.top();
            pending.pop();
            // Entries of vanished or changed pairs are stale; a vanished block links to the end.
            if (next[left] == n || value[left] + value[next[left]] != sum) continue;
            const int right = next[left], before = previous[left];
            descents -= (before >= 0 && falls(before)) + falls(left) + falls(right);
            value[left] = sum;
            next[left] = exchange(next[right], n);
            if (next[left] < n) {
                previous[next[left]] = left;
                pending.emplace(sum + value[next[left]], left);
            }
            if (before >= 0) pending.emplace(value[before] + sum, before);
            descents += (before >= 0 && falls(before)) + falls(left);
            ++merges;
        }
        return merges;
    }
};
