// Time: O(n log n + n * d)
// Space: O(n)
// Topic: Dynamic Programming, Sorting
class Solution {
public:
    int maxJumps(vector<int>& arr, int d) {
        const int n = arr.size();
        vector<int> order(n), visits(n, 1);
        iota(order.begin(), order.end(), 0);
        // Jumps only go down, so lower bars are finished first.
        sort(order.begin(), order.end(), [&](int a, int b) { return arr[a] < arr[b]; });
        for (int from : order) {
            for (int step : {-1, 1}) {
                for (int i = 1; i <= d; ++i) {
                    const int to = from + step * i;
                    // The first bar that is not lower blocks everything behind it.
                    if (to < 0 || to >= n || arr[to] >= arr[from]) break;
                    visits[from] = max(visits[from], visits[to] + 1);
                }
            }
        }
        return *max_element(visits.begin(), visits.end());
    }
};
