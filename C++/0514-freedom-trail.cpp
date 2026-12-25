// Time: O(k * r^2) for ring length r and key length k
// Space: O(r)
// Topic: Dynamic Programming, String
class Solution {
public:
    int findRotateSteps(string ring, string key) {
        const int size = ring.size();
        constexpr int unreachable = INT_MAX / 2;
        // steps[p]: fewest rotations so far that leave ring position p at the top.
        vector<int> steps(size, unreachable);
        steps[0] = 0;
        for (char letter : key) {
            vector<int> next(size, unreachable);
            for (int to = 0; to < size; ++to) {
                if (ring[to] != letter) continue;
                for (int from = 0; from < size; ++from) {
                    const int distance = abs(to - from);
                    next[to] = min(next[to], steps[from] + min(distance, size - distance));
                }
            }
            steps.swap(next);
        }
        // Every key letter also needs one press.
        return *min_element(steps.begin(), steps.end()) + static_cast<int>(key.size());
    }
};
