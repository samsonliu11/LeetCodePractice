// Time: O(m * k * log(min(n, k)))
// Space: O(k)
// Topic: Heap, Matrix
class Solution {
public:
    int kthSmallest(vector<vector<int>>& mat, int k) {
        vector<int> sums{0};
        for (const vector<int>& row : mat) sums = smallestPairs(sums, row, k);
        return sums[k - 1];
    }

private:
    // The k smallest a + b in ascending order; larger prefixes can never become useful later.
    static vector<int> smallestPairs(const vector<int>& a, const vector<int>& b, int k) {
        // Entries are (sum, index in a, index in b); each b starts paired with a[0].
        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<>> heap;
        for (int j = 0; j < min<int>(b.size(), k); ++j) heap.emplace(a[0] + b[j], 0, j);
        vector<int> sums;
        while (static_cast<int>(sums.size()) < k && !heap.empty()) {
            const auto [sum, i, j] = heap.top();
            heap.pop();
            sums.push_back(sum);
            if (i + 1 < static_cast<int>(a.size())) heap.emplace(a[i + 1] + b[j], i + 1, j);
        }
        return sums;
    }
};
