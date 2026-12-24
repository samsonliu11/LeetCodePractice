// Time: O(n^3)
// Space: O(n^2)
// Topic: Graph, Game Theory, Topological Sort
class Solution {
public:
    int catMouseGame(vector<vector<int>>& graph) {
        const int n = graph.size();
        enum { kDraw, kMouse, kCat };
        const auto index = [&](int mouse, int cat, int mover) { return (mouse * n + cat) * 2 + mover - 1; };
        vector<char> winner(2 * n * n, kDraw);
        vector<int> options(2 * n * n);
        vector<array<int, 3>> decided;
        const auto decide = [&](int mouse, int cat, int mover, char result) {
            char& state = winner[index(mouse, cat, mover)];
            if (state != kDraw) return;
            state = result;
            decided.push_back({mouse, cat, mover});
        };
        for (int mouse = 0; mouse < n; ++mouse) {
            for (int cat = 1; cat < n; ++cat) {
                options[index(mouse, cat, kMouse)] = graph[mouse].size();
                options[index(mouse, cat, kCat)] = graph[cat].size() - count(graph[cat].begin(), graph[cat].end(), 0);
            }
        }
        for (int cat = 1; cat < n; ++cat) {
            for (int mover : {kMouse, kCat}) {
                decide(0, cat, mover, kMouse);
                decide(cat, cat, mover, kCat);
            }
        }
        // Propagate results backwards; states never reached are draws.
        while (!decided.empty()) {
            const auto [mouse, cat, mover] = decided.back();
            decided.pop_back();
            const char result = winner[index(mouse, cat, mover)];
            const int previous = kMouse + kCat - mover;
            for (int from : graph[previous == kMouse ? mouse : cat]) {
                if (previous == kCat && from == 0) continue;
                const int m = previous == kMouse ? from : mouse, c = previous == kMouse ? cat : from;
                // The player wins with one good move and loses only when all moves lose.
                if (result == previous || --options[index(m, c, previous)] == 0) decide(m, c, previous, result);
            }
        }
        return winner[index(1, 2, kMouse)];
    }
};
