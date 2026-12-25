// Time: O(n * s^2) for s search steps
// Space: O(1)
// Topic: Geometry, Ternary Search, Math
class Solution {
public:
    double getMinDistSum(vector<vector<int>>& positions) {
        // The total distance is convex, and so is its minimum over y as a function of x.
        const auto total = [&](double x, double y) {
            double sum = 0;
            for (const auto& p : positions) sum += hypot(x - p[0], y - p[1]);
            return sum;
        };
        return minimum([&](double x) {
            return minimum([&](double y) { return total(x, y); });
        });
    }

private:
    // Minimum of a convex function on [0, 100].
    template <typename Function>
    static double minimum(const Function& f) {
        double low = 0, high = 100;
        for (int step = 0; step < 60; ++step) {
            const double a = low + (high - low) / 3, b = high - (high - low) / 3;
            if (f(a) < f(b)) {
                high = b;
            } else {
                low = a;
            }
        }
        return f((low + high) / 2);
    }
};
