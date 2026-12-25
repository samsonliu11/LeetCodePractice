// Time: O(l + q) for l lamps and q queries
// Space: O(l)
// Topic: Hash Table, Simulation
class Solution {
public:
    vector<int> gridIllumination(int n, vector<vector<int>>& lamps, vector<vector<int>>& queries) {
        // Lit lamps on every row, column, falling diagonal and rising diagonal.
        array<unordered_map<int, int>, 4> lines;
        const auto change = [&](int row, int col, int amount) {
            const array<int, 4> keys{row, col, row - col, row + col};
            for (int i = 0; i < 4; ++i) lines[i][keys[i]] += amount;
        };
        unordered_set<long long> lit;
        const auto cell = [n](int row, int col) { return static_cast<long long>(row) * n + col; };
        for (const auto& lamp : lamps) {
            if (lit.insert(cell(lamp[0], lamp[1])).second) change(lamp[0], lamp[1], 1);
        }

        const auto shines = [](const unordered_map<int, int>& line, int key) {
            const auto it = line.find(key);
            return it != line.end() && it->second > 0;
        };
        vector<int> answer;
        answer.reserve(queries.size());
        for (const auto& query : queries) {
            const int row = query[0], col = query[1];
            answer.push_back(shines(lines[0], row) || shines(lines[1], col) ||
                             shines(lines[2], row - col) || shines(lines[3], row + col));
            for (int r = max(0, row - 1); r <= min(n - 1, row + 1); ++r) {
                for (int c = max(0, col - 1); c <= min(n - 1, col + 1); ++c) {
                    if (lit.erase(cell(r, c))) change(r, c, -1);
                }
            }
        }
        return answer;
    }
};
