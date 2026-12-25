// Time: O(n * l * a + n * 2^a * a) for word length l and alphabet size a
// Space: O(n + 2^a)
// Topic: Trie, Bitmask, Dynamic Programming, Recursion
class Solution {
public:
    int minInversions(vector<string>& words, vector<int>& target) {
        const int n = words.size();
        vector<int> position(n), order(n);
        for (int i = 0; i < n; ++i) position[target[i]] = i;
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) { return words[a] < words[b]; });
        vector<int> ranks(n);
        for (int i = 0; i < n; ++i) ranks[i] = position[order[i]];

        // Handles the words [begin, end) sharing a prefix of the given length and sorts their ranks.
        const function<long long(int, int, size_t)> visit = [&](int begin, int end, size_t length) {
            long long total = 0;
            const int first = begin;
            if (words[order[begin]].size() == length) {
                for (int i = ++begin; i < end; ++i) total += ranks[i] < ranks[first];
            }
            vector<int> bounds{begin};
            while (bounds.back() < end) {
                int next = bounds.back();
                const char letter = words[order[next]][length];
                while (next < end && words[order[next]][length] == letter) ++next;
                total += visit(bounds.back(), next, length + 1);
                bounds.push_back(next);
            }
            const int children = static_cast<int>(bounds.size()) - 1;
            if (children > 1) {
                // before[a][b]: inversions between children a and b when a is visited first.
                array<array<long long, 10>, 10> before{};
                for (int a = 0; a < children; ++a) {
                    for (int b = a + 1; b < children; ++b) {
                        int i = bounds[a];
                        for (int j = bounds[b]; j < bounds[b + 1]; ++j) {
                            while (i < bounds[a + 1] && ranks[i] < ranks[j]) ++i;
                            before[a][b] += bounds[a + 1] - i;
                            before[b][a] += i - bounds[a];
                        }
                    }
                }
                vector<long long> best(1 << children, LLONG_MAX);
                best[0] = 0;
                for (int placed = 0; placed + 1 < 1 << children; ++placed) {
                    for (int c = 0; c < children; ++c) {
                        if (placed >> c & 1) continue;
                        long long cost = best[placed];
                        for (int a = 0; a < children; ++a) cost += placed >> a & 1 ? before[a][c] : 0;
                        best[placed | 1 << c] = min(best[placed | 1 << c], cost);
                    }
                }
                total += best.back();
            }
            // A single child without a word before it has sorted these ranks already.
            if (children > 1 || begin > first) sort(ranks.begin() + first, ranks.begin() + end);
            return total;
        };
        return static_cast<int>(visit(0, n, 0));
    }
};
