// Time: O(n * k^3)
// Space: O(n * k^2)
// Topic: Dynamic Programming, Prefix Sum
class Solution {
public:
    int minTravelTime(int, int n, int k, vector<int>& position, vector<int>& time) {
        vector<int> sum(n + 1);
        partial_sum(time.begin(), time.end(), sum.begin() + 1);
        constexpr int kFar = 1e9;
        // best[i][used][run]: sign i is kept, used signs removed so far, run of them right before i.
        vector<vector<vector<int>>> best(n, vector<vector<int>>(k + 1, vector<int>(k + 1, kFar)));
        best[0][0][0] = 0;
        for (int i = 0; i + 1 < n; ++i) {
            for (int used = 0; used <= k; ++used) {
                for (int run = 0; run <= min(used, i); ++run) {
                    if (best[i][used][run] == kFar) continue;
                    // The removed signs passed their times on to sign i.
                    const int rate = sum[i + 1] - sum[i - run];
                    for (int next = i + 1; next < n && used + next - i - 1 <= k; ++next) {
                        const int removed = next - i - 1;
                        int& cost = best[next][used + removed][removed];
                        cost = min(cost, best[i][used][run] + rate * (position[next] - position[i]));
                    }
                }
            }
        }
        return *min_element(best[n - 1][k].begin(), best[n - 1][k].end());
    }
};
