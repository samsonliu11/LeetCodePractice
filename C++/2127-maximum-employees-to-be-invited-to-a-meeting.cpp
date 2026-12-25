// Time: O(n)
// Space: O(n)
// Topic: Graph, Topological Sort
class Solution {
public:
    int maximumInvitations(vector<int>& favorite) {
        const int n = favorite.size();
        vector<int> fans(n), chain(n, 1);
        for (int person : favorite) ++fans[person];
        // Peel everyone outside the cycles; chain[v] is the longest admirer chain ending at v.
        vector<int> peeled;
        for (int i = 0; i < n; ++i) {
            if (fans[i] == 0) peeled.push_back(i);
        }
        for (size_t head = 0; head < peeled.size(); ++head) {
            const int to = favorite[peeled[head]];
            chain[to] = max(chain[to], chain[peeled[head]] + 1);
            if (--fans[to] == 0) peeled.push_back(to);
        }

        int longest = 0, paired = 0;
        for (int i = 0; i < n; ++i) {
            if (fans[i] == 0) continue;
            int length = 0;
            for (int v = i; fans[v] != 0; v = favorite[v]) {
                fans[v] = 0;
                ++length;
            }
            // Mutual favorites seat a chain on both outer sides, and such groups can share a table.
            if (length == 2) paired += chain[i] + chain[favorite[i]];
            longest = max(longest, length);
        }
        return max(longest, paired);
    }
};
