// Time: O(n log n)
// Space: O(n)
// Topic: Stack, Sorting, Simulation
class Solution {
public:
    vector<int> survivedRobotsHealths(vector<int>& positions, vector<int>& healths, string directions) {
        const int n = positions.size();
        vector<int> order(n), right;
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) { return positions[a] < positions[b]; });
        for (const int robot : order) {
            if (directions[robot] == 'R') {
                right.push_back(robot);
                continue;
            }
            // A left mover meets the right movers before it from the nearest one on.
            while (!right.empty() && healths[robot]) {
                const int other = right.back();
                if (healths[other] > healths[robot]) {
                    --healths[other];
                    healths[robot] = 0;
                } else {
                    healths[robot] = healths[other] == healths[robot] ? 0 : healths[robot] - 1;
                    healths[other] = 0;
                    right.pop_back();
                }
            }
        }
        healths.erase(remove(healths.begin(), healths.end(), 0), healths.end());
        return healths;
    }
};
