// Time: O(n log n)
// Space: O(n)
// Topic: Greedy, Sorting
class Solution {
public:
    long long minDamage(int power, vector<int>& damage, vector<int>& health) {
        const int n = damage.size();
        vector<pair<int, int>> enemies(n);
        for (int i = 0; i < n; ++i) enemies[i] = {damage[i], (health[i] + power - 1) / power};
        // Exchange argument: the greatest damage per second of effort goes first.
        sort(enemies.begin(), enemies.end(), [](const auto& a, const auto& b) {
            return a.first * b.second > b.first * a.second;
        });
        long long time = 0, total = 0;
        for (const auto& [hurt, seconds] : enemies) {
            time += seconds;
            total += time * hurt;
        }
        return total;
    }
};
