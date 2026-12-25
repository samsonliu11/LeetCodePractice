// Time: O((x + q) log x) for coordinates up to x
// Space: O(x + q)
// Topic: Fenwick Tree, Union-Find, Offline Queries
class Solution {
public:
    vector<bool> getResults(vector<vector<int>>& queries) {
        int limit = 1;
        for (const auto& query : queries) limit = max(limit, query[1] + 1);
        // previous[x] leads to the closest obstacle at or left of x; 0 and limit always count.
        vector<int> previous(limit + 1), following(limit + 1, limit), widest(limit + 1);
        const auto obstacle = [&](int x) {
            while (previous[x] != x) x = previous[x] = previous[previous[x]];
            return x;
        };
        const auto raise = [&](int end, int gap) {
            for (int i = end; i <= limit; i += i & -i) widest[i] = max(widest[i], gap);
        };
        previous[limit] = limit;
        for (const auto& query : queries) {
            if (query[0] == 1) previous[query[1]] = query[1];
        }
        for (int x = 1, last = 0; x <= limit; ++x) {
            if (previous[x] != x) {
                previous[x] = last;
                continue;
            }
            following[last] = x;
            raise(x, x - last);
            last = x;
        }
        vector<bool> results;
        for (size_t i = queries.size(); i-- > 0;) {
            const int x = queries[i][1];
            if (queries[i][0] == 1) {
                // Undo the obstacle: the gap ending at its successor absorbs the one before it.
                const int before = obstacle(x - 1), after = following[x];
                previous[x] = before;
                following[before] = after;
                raise(after, after - before);
                continue;
            }
            const int last = obstacle(x);
            int best = x - last;
            for (int j = last; j; j &= j - 1) best = max(best, widest[j]);
            results.push_back(best >= queries[i][2]);
        }
        reverse(results.begin(), results.end());
        return results;
    }
};
