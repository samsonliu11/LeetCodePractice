// Time: O(n + q log n)
// Space: O(n)
// Topic: Fenwick Tree, String
class Solution {
public:
    vector<int> minDeletions(string s, vector<vector<int>>& queries) {
        const int n = s.size();
        // same[i]: s[i] equals s[i - 1]; every such pair inside the range costs one deletion.
        vector<int> tree(n + 1), same(n + 1);
        const auto add = [&](int i, int change) {
            same[i] += change;
            for (; i <= n; i += i & -i) tree[i] += change;
        };
        const auto prefix = [&](int i) {
            int sum = 0;
            for (; i > 0; i &= i - 1) sum += tree[i];
            return sum;
        };
        for (int i = 1; i < n; ++i) {
            if (s[i] == s[i - 1]) add(i, 1);
        }
        vector<int> answer;
        for (const auto& query : queries) {
            if (query[0] == 2) {
                answer.push_back(prefix(query[2]) - prefix(query[1]));
                continue;
            }
            // Flipping a letter inverts its relation to both neighbours.
            for (const int i : {query[1], query[1] + 1}) {
                if (0 < i && i < n) add(i, same[i] ? -1 : 1);
            }
        }
        return answer;
    }
};
