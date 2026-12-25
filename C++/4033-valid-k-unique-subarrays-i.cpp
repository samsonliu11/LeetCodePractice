// Time: O((n + q) log n)
// Space: O(n log n + q)
// Topic: Hash Table, Segment Tree, Fenwick Tree, Offline Queries
class Solution {
public:
    vector<bool> validSubarrays(vector<int>& nums, int k, vector<vector<int>>& queries) {
        const int n = nums.size(), q = queries.size();
        vector<int> values(nums), rank(n);
        sort(values.begin(), values.end());
        values.erase(unique(values.begin(), values.end()), values.end());
        for (int i = 0; i < n; ++i) {
            rank[i] = lower_bound(values.begin(), values.end(), nums[i]) - values.begin();
        }
        int leaves = 1;
        while (leaves < static_cast<int>(values.size())) leaves *= 2;
        // Tree nodes hold ids interned by their children: equal parity sets share the root id.
        vector<int> node(2 * leaves), state(n + 1);
        unordered_map<long long, int> ids;
        ids.reserve(n * 4);
        const auto intern = [&](int left, int right) {
            if (!left && !right) return 0;
            const long long key = static_cast<long long>(left) << 32 | right;
            return ids.emplace(key, static_cast<int>(ids.size()) + 2).first->second;
        };
        for (int i = 0; i < n; ++i) {
            int v = rank[i] + leaves;
            node[v] ^= 1;
            while (v /= 2) node[v] = intern(node[2 * v], node[2 * v + 1]);
            state[i + 1] = node[1];
        }
        // Distinct values in [l, r]: latest occurrences up to r that lie at or after l.
        vector<vector<int>> ending(n);
        for (int i = 0; i < q; ++i) ending[queries[i][1]].push_back(i);
        vector<int> tree(n + 1), last(values.size(), -1);
        const auto add = [&](int i, int change) {
            for (++i; i <= n; i += i & -i) tree[i] += change;
        };
        vector<bool> answer(q);
        int distinct = 0;
        for (int r = 0; r < n; ++r) {
            int& previous = last[rank[r]];
            if (previous >= 0) add(previous, -1);
            else ++distinct;
            add(previous = r, 1);
            for (const int i : ending[r]) {
                const int l = queries[i][0];
                if (state[l] != state[r + 1]) continue;
                int count = distinct;
                for (int j = l; j; j &= j - 1) count -= tree[j];
                answer[i] = count == k;
            }
        }
        return answer;
    }
};
