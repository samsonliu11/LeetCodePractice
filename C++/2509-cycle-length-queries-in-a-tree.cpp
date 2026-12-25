// Time: O(q * n)
// Space: O(1) excluding the output
// Topic: Tree, Bit Manipulation
class Solution {
public:
    vector<int> cycleLengthQueries(int, vector<vector<int>>& queries) {
        vector<int> answer;
        answer.reserve(queries.size());
        for (const auto& query : queries) {
            int length = 1;
            // The larger label is at least as deep, so its parent is always on the path.
            for (int a = query[0], b = query[1]; a != b; ++length) (a > b ? a : b) /= 2;
            answer.push_back(length);
        }
        return answer;
    }
};
