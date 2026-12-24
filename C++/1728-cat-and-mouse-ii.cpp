// Time: O(P^2 * J) for P cells and J reachable jumps per cell
// Space: O(P^2)
// Topic: Graph, Game Theory, Breadth-First Search
class Solution {
public:
    bool canMouseWin(vector<string>& grid, int catJump, int mouseJump) {
        const int rows = grid.size(), cols = grid[0].size(), cells = rows * cols;
        int catStart = 0, mouseStart = 0, food = 0;
        // Jumps are symmetric, so one table serves as both successors and predecessors.
        array<vector<vector<int>>, 2> jumps{vector<vector<int>>(cells), vector<vector<int>>(cells)};
        for (int cell = 0; cell < cells; ++cell) {
            const char kind = grid[cell / cols][cell % cols];
            if (kind == '#') continue;
            if (kind == 'C') catStart = cell;
            if (kind == 'M') mouseStart = cell;
            if (kind == 'F') food = cell;
            jumps[kMouse][cell] = reachable(grid, cell, mouseJump);
            jumps[kCat][cell] = reachable(grid, cell, catJump);
        }

        // Backward closure of the positions where the mouse can force a win; all others favour the cat.
        const auto index = [&](int mouse, int cat, int mover) { return (mouse * cells + cat) * 2 + mover; };
        vector<char> winning(2 * cells * cells);
        vector<int> escapes(2 * cells * cells, -1);
        vector<array<int, 3>> frontier;
        const auto mark = [&](int mouse, int cat, int mover) {
            char& state = winning[index(mouse, cat, mover)];
            if (!state) frontier.push_back({mouse, cat, mover});
            state = true;
        };
        for (int cat = 0; cat < cells; ++cat) {
            if (cat != food && !jumps[kCat][cat].empty()) mark(food, cat, kCat);
        }
        for (size_t head = 0; head < frontier.size(); ++head) {
            const auto [mouse, cat, mover] = frontier[head];
            const int previous = 1 - mover;
            for (int from : jumps[previous][previous == kMouse ? mouse : cat]) {
                const int m = previous == kMouse ? from : mouse, c = previous == kMouse ? cat : from;
                // The game is already over when the players meet or someone stands on the food.
                if (m == c || m == food || c == food) continue;
                if (previous == kMouse) {
                    mark(m, c, kMouse);
                    continue;
                }
                int& left = escapes[index(m, c, kCat)];
                if (left < 0) left = jumps[kCat][c].size();
                if (--left == 0) mark(m, c, kCat);
            }
        }
        return winning[index(mouseStart, catStart, kMouse)];
    }

private:
    enum { kMouse, kCat };

    static vector<int> reachable(const vector<string>& grid, int cell, int limit) {
        const int rows = grid.size(), cols = grid[0].size();
        constexpr int kMoves[5] = {0, 1, 0, -1, 0};
        vector<int> cells{cell};
        for (int d = 0; d < 4; ++d) {
            int r = cell / cols, c = cell % cols;
            for (int step = 0; step < limit; ++step) {
                r += kMoves[d];
                c += kMoves[d + 1];
                if (r < 0 || r >= rows || c < 0 || c >= cols || grid[r][c] == '#') break;
                cells.push_back(r * cols + c);
            }
        }
        return cells;
    }
};
