// Time: O(n + q)
// Space: O(n)
// Topic: Greedy, Linked List, Graph
class Solution {
public:
    vector<int> shortestDistanceAfterQueries(int n, vector<vector<int>>& queries) {
        // next[v] is the following city on the current best path; n marks a bypassed city.
        vector<int> next(n), answer;
        iota(next.begin(), next.end(), 1);
        int length = n - 1;
        answer.reserve(queries.size());
        for (const auto& query : queries) {
            while (next[query[0]] < query[1]) {
                const int skipped = next[query[0]];
                next[query[0]] = next[skipped];
                next[skipped] = n;
                --length;
            }
            answer.push_back(length);
        }
        return answer;
    }
};
