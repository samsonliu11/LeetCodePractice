// Time: O((n + k) log(n + k))
// Space: O(n + k)
// Topic: Ordered Set, Sorting
class Solution {
public:
    vector<int> closestRoom(vector<vector<int>>& rooms, vector<vector<int>>& queries) {
        const auto by_size = [](const vector<vector<int>>& items) {
            vector<int> order(items.size());
            iota(order.begin(), order.end(), 0);
            sort(order.begin(), order.end(),
                 [&](int a, int b) { return items[a][1] > items[b][1]; });
            return order;
        };
        const vector<int> large_first = by_size(rooms);
        vector<int> answer(queries.size(), -1);
        // Handling strict queries first means eligible rooms are only ever added.
        set<int> ids;
        size_t added = 0;
        for (int q : by_size(queries)) {
            const int preferred = queries[q][0];
            while (added < rooms.size() && rooms[large_first[added]][1] >= queries[q][1]) {
                ids.insert(rooms[large_first[added++]][0]);
            }
            if (ids.empty()) continue;
            auto above = ids.lower_bound(preferred);
            if (above == ids.begin()) {
                answer[q] = *above;
                continue;
            }
            const int below = *prev(above);
            const bool take_below = above == ids.end() || preferred - below <= *above - preferred;
            answer[q] = take_below ? below : *above;
        }
        return answer;
    }
};
