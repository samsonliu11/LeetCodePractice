#include "test_util.h"

#include "../../C++/1728-cat-and-mouse-ii.cpp"

// Forward induction on the number of remaining turns, exactly as the 1000-turn rule states.
static bool brute(const vector<string>& grid, int catJump, int mouseJump) {
    const int rows = grid.size(), cols = grid[0].size(), cells = rows * cols;
    int cat = 0, mouse = 0, food = 0;
    for (int i = 0; i < cells; ++i) {
        const char kind = grid[i / cols][i % cols];
        if (kind == 'C') cat = i;
        if (kind == 'M') mouse = i;
        if (kind == 'F') food = i;
    }
    const auto moves = [&](int from, int limit) {
        vector<int> out{from};
        for (auto [dr, dc] : {pair{0, 1}, {1, 0}, {0, -1}, {-1, 0}})
            for (int s = 1; s <= limit; ++s) {
                const int r = from / cols + dr * s, c = from % cols + dc * s;
                if (r < 0 || r >= rows || c < 0 || c >= cols || grid[r][c] == '#') break;
                out.push_back(r * cols + c);
            }
        return out;
    };
    // wins[m][c]: the mouse, to move, wins with the given number of turns left.
    vector<vector<char>> mouseToMove(cells, vector<char>(cells)), catToMove = mouseToMove;
    for (int turn = 0; turn < 1000; ++turn) {
        auto nextMouse = mouseToMove, nextCat = catToMove;
        for (int m = 0; m < cells; ++m)
            for (int c = 0; c < cells; ++c) {
                if (grid[m / cols][m % cols] == '#' || grid[c / cols][c % cols] == '#') continue;
                if (m == c || c == food || m == food) {
                    nextMouse[m][c] = nextCat[m][c] = m == food && c != food;
                    continue;
                }
                const auto own = moves(m, mouseJump), other = moves(c, catJump);
                nextMouse[m][c] = any_of(own.begin(), own.end(), [&](int to) { return catToMove[to][c]; });
                nextCat[m][c] = all_of(other.begin(), other.end(), [&](int to) { return mouseToMove[m][to]; });
            }
        if (nextMouse == mouseToMove && nextCat == catToMove) break;
        mouseToMove = nextMouse;
        catToMove = nextCat;
    }
    return mouseToMove[mouse][cat];
}

static vector<string> random_grid(int rows, int cols, int walls) {
    vector<string> grid(rows, string(cols, '.'));
    for (auto& row : grid)
        for (char& cell : row) cell = test::rand_int(0, 99) < walls ? '#' : '.';
    vector<int> cells(rows * cols);
    iota(cells.begin(), cells.end(), 0);
    shuffle(cells.begin(), cells.end(), test::rng());
    for (int i = 0; i < 3; ++i) grid[cells[i] / cols][cells[i] % cols] = "CMF"[i];
    return grid;
}

int main() {
    const auto solve = [](vector<string> grid, int cat, int mouse) { return Solution().canMouseWin(grid, cat, mouse); };
    CHECK_EQ(solve({"####F", "#C...", "M...."}, 1, 2), true);
    CHECK_EQ(solve({"M.C...F"}, 1, 4), true);
    CHECK_EQ(solve({"M.C...F"}, 1, 3), false);
    int wins = 0;
    for (int round = 0; round < 250; ++round) {
        const int rows = test::rand_int(1, 4), cols = test::rand_int(3, 4);
        const auto grid = random_grid(rows, cols, test::rand_int(0, 40));
        const int cat = test::rand_int(1, 3), mouse = test::rand_int(1, 3);
        const bool expected = brute(grid, cat, mouse);
        wins += expected;
        CHECK_EQ(solve(grid, cat, mouse), expected);
    }
    CHECK(wins > 20 && wins < 230);
    const auto open = random_grid(8, 8, 0);
    CHECK_FAST(test::elapsed_ms([&] { solve(open, 8, 8); }), 100);
    return test::finish("1728");
}
