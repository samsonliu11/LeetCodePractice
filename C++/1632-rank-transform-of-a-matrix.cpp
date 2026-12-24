// Time: O(m * n * log(m * n))
// Space: O(m * n)
// Topic: Matrix, Union-Find, Sorting
class Solution {
public:
    vector<vector<int>> matrixRankTransform(vector<vector<int>>& matrix) {
        const int rows = matrix.size(), cols = matrix[0].size();
        vector<int> order(rows * cols);
        iota(order.begin(), order.end(), 0);
        const auto value = [&](int cell) { return matrix[cell / cols][cell % cols]; };
        sort(order.begin(), order.end(), [&](int a, int b) { return value(a) < value(b); });

        // Lines 0..rows-1 are rows and the rest are columns; equal cells tie their two lines together.
        vector<int> root(rows + cols), used(rows + cols), rank(rows + cols);
        iota(root.begin(), root.end(), 0);
        const auto find = [&](int line) {
            while (root[line] != line) line = root[line] = root[root[line]];
            return line;
        };
        vector<vector<int>> answer(rows, vector<int>(cols));
        for (size_t begin = 0, end = 0; begin < order.size(); begin = end) {
            const int current = value(order[begin]);
            for (; end < order.size() && value(order[end]) == current; ++end) {
                root[find(order[end] / cols)] = find(rows + order[end] % cols);
            }
            const auto lines = [&](size_t i) { return array{order[i] / cols, rows + order[i] % cols}; };
            for (size_t i = begin; i < end; ++i) {
                for (int line : lines(i)) rank[find(line)] = max(rank[find(line)], used[line] + 1);
            }
            for (size_t i = begin; i < end; ++i) {
                answer[order[i] / cols][order[i] % cols] = rank[find(order[i] / cols)];
            }
            for (size_t i = begin; i < end; ++i) {
                for (int line : lines(i)) used[line] = answer[order[i] / cols][order[i] % cols];
            }
            for (size_t i = begin; i < end; ++i) {
                for (int line : lines(i)) {
                    root[line] = line;
                    rank[line] = 0;
                }
            }
        }
        return answer;
    }
};
