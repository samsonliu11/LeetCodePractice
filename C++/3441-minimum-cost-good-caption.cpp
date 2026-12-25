// Time: O(a * n) for alphabet size a
// Space: O(a * n)
// Topic: Dynamic Programming, String, Greedy
class Solution {
public:
    string minCostGoodCaption(string caption) {
        const int n = caption.size();
        if (n < 3) return "";
        constexpr int kFar = 1e8;
        const auto cost = [&](int i, int c) { return abs(caption[i] - 'a' - c); };
        // go[i][c]: cheapest suffix from i after a complete run of c, which may still continue.
        // open[i]: cheapest suffix that starts a new run at i, using the smallest letter start[i].
        vector<array<int, 26>> go(n + 1);
        vector<int> open(n + 1, kFar), start(n + 1);
        go[n].fill(0);
        for (int i = n - 1; i >= 0; --i) {
            for (int c = 0; i + 3 <= n && c < 26; ++c) {
                const int total = cost(i, c) + cost(i + 1, c) + cost(i + 2, c) + go[i + 3][c];
                if (total < open[i]) {
                    open[i] = total;
                    start[i] = c;
                }
            }
            for (int c = 0; c < 26; ++c) go[i][c] = min(open[i], cost(i, c) + go[i + 1][c]);
        }
        string best;
        int c = start[0];
        best.append(3, static_cast<char>('a' + c));
        for (int i = 3; i < n; i = best.size()) {
            const bool stay = cost(i, c) + go[i + 1][c] == go[i][c];
            // Prefer the smaller next letter among the optimal choices.
            if (stay && (open[i] > go[i][c] || c <= start[i])) {
                best += static_cast<char>('a' + c);
            } else {
                c = start[i];
                best.append(3, static_cast<char>('a' + c));
            }
        }
        return best;
    }
};
