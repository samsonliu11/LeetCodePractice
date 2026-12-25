// Time: O(r * m * n) for r rounds, r at most m + n
// Space: O(m * n)
// Topic: Simulation, Depth-First Search, Matrix
class Solution {
public:
    int containVirus(vector<vector<int>>& isInfected) {
        const int m = isInfected.size(), n = isInfected[0].size();
        const auto neighbors = [&](int cell, const auto& visit) {
            const int r = cell / n, c = cell % n;
            if (r) visit(cell - n);
            if (r + 1 < m) visit(cell + n);
            if (c) visit(cell - 1);
            if (c + 1 < n) visit(cell + 1);
        };
        const auto at = [&](int cell) -> int& { return isInfected[cell / n][cell % n]; };
        for (int used = 0;;) {
            // Each region: its cells, the cells it threatens and the walls around it.
            struct Region { vector<int> cells, threatened; int walls = 0; };
            vector<Region> regions;
            vector<char> seen(m * n);
            vector<int> mark(m * n, -1);
            for (int start = 0; start < m * n; ++start) {
                if (at(start) != 1 || seen[start]) continue;
                const int id = regions.size();
                Region region;
                region.cells.push_back(start);
                seen[start] = 1;
                for (size_t i = 0; i < region.cells.size(); ++i) {
                    neighbors(region.cells[i], [&](int next) {
                        if (at(next) == 1 && !seen[next]) {
                            seen[next] = 1;
                            region.cells.push_back(next);
                        } else if (at(next) == 0) {
                            ++region.walls;
                            if (mark[next] != id) region.threatened.push_back(next);
                            mark[next] = id;
                        }
                    });
                }
                regions.push_back(std::move(region));
            }
            const auto worst = max_element(regions.begin(), regions.end(), [](const Region& a, const Region& b) {
                return a.threatened.size() < b.threatened.size();
            });
            if (worst == regions.end() || worst->threatened.empty()) return used;
            used += worst->walls;
            for (auto region = regions.begin(); region != regions.end(); ++region) {
                // Fenced cells turn to 2 and take no further part.
                if (region == worst) {
                    for (const int cell : region->cells) at(cell) = 2;
                } else {
                    for (const int cell : region->threatened) at(cell) = 1;
                }
            }
        }
    }
};
