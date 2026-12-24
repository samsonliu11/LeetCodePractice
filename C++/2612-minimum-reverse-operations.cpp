// Time: O(n * alpha(n))
// Space: O(n)
// Topic: Breadth-First Search, Union-Find
class Solution {
public:
    vector<int> minReverseOperations(int n, int p, vector<int>& banned, int k) {
        // next[i] leads to the closest unvisited index >= i with the same parity.
        vector<int> next(n + 2);
        iota(next.begin(), next.end(), 0);
        const auto find = [&](int i) {
            while (next[i] != i) i = next[i] = next[next[i]];
            return i;
        };
        for (int blocked : banned) next[blocked] = blocked + 2;
        next[p] = p + 2;

        vector<int> operations(n, -1), order{p};
        order.reserve(n);
        operations[p] = 0;
        for (size_t head = 0; head < order.size(); ++head) {
            const int position = order[head];
            // A window starting at s moves the one from position to 2s + k - 1 - position.
            const int first = max(0, position - k + 1), last = min(position, n - k);
            const int low = 2 * first + k - 1 - position, high = 2 * last + k - 1 - position;
            for (int target = find(low); target <= high; target = find(target)) {
                operations[target] = operations[position] + 1;
                order.push_back(target);
                next[target] = target + 2;
            }
        }
        return operations;
    }
};
