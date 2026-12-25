// Time: O(n)
// Space: O(1)
// Topic: Greedy, Math, Graph
class Solution {
public:
    long long maxScore(int n, vector<vector<int>>& edges) {
        // Labels fan out from n: n and n-1 touch, and each i touches i+2.
        long long score = static_cast<long long>(n) * (n - 1);
        for (long long i = 1; i + 2 <= n; ++i) score += i * (i + 2);
        // A cycle also joins the two smallest labels.
        return static_cast<int>(edges.size()) == n ? score + 2 : score;
    }
};
