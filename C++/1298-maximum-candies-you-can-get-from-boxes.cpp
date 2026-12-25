// Time: O(n + s) for s listed keys and contained boxes
// Space: O(n)
// Topic: Graph, Breadth-First Search, Simulation
class Solution {
public:
    int maxCandies(vector<int>& status, vector<int>& candies, vector<vector<int>>& keys,
                   vector<vector<int>>& containedBoxes, vector<int>& initialBoxes) {
        const int n = status.size();
        vector<char> unlocked(status.begin(), status.end()), owned(n), queued(n);
        vector<int> ready;
        // A box is opened as soon as both conditions hold, whichever comes last.
        const auto check = [&](int box) {
            if (unlocked[box] && owned[box] && !queued[box]) {
                queued[box] = 1;
                ready.push_back(box);
            }
        };
        const auto receive = [&](const vector<int>& boxes) {
            for (int box : boxes) {
                owned[box] = 1;
                check(box);
            }
        };
        receive(initialBoxes);
        int total = 0;
        while (!ready.empty()) {
            const int box = ready.back();
            ready.pop_back();
            total += candies[box];
            for (int key : keys[box]) {
                unlocked[key] = 1;
                check(key);
            }
            receive(containedBoxes[box]);
        }
        return total;
    }
};
