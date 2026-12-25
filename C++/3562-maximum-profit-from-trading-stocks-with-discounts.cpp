// Time: O(n * b^2) for budget b
// Space: O(n * b)
// Topic: Tree, Dynamic Programming, Knapsack
class Solution {
public:
    int maxProfit(int n, vector<int>& present, vector<int>& future, vector<vector<int>>& hierarchy,
                  int budget) {
        vector<vector<int>> reports(n);
        for (const auto& link : hierarchy) reports[link[0] - 1].push_back(link[1] - 1);
        // Result[d][b]: best subtree profit with budget b; d = 1 when the boss bought.
        using Result = array<vector<int>, 2>;
        const function<Result(int)> visit = [&](int v) {
            Result below{vector<int>(budget + 1), vector<int>(budget + 1)};
            for (const int report : reports[v]) {
                const Result part = visit(report);
                for (int bought = 0; bought < 2; ++bought) {
                    auto& sum = below[bought];
                    for (int b = budget; b >= 0; --b) {
                        int best = 0;
                        for (int spent = 0; spent <= b; ++spent) {
                            best = max(best, sum[b - spent] + part[bought][spent]);
                        }
                        sum[b] = best;
                    }
                }
            }
            Result result{below[0], below[0]};
            for (int discount = 0; discount < 2; ++discount) {
                const int price = discount ? present[v] / 2 : present[v];
                for (int b = price; b <= budget; ++b) {
                    result[discount][b] = max(result[discount][b], below[1][b - price] + future[v] - price);
                }
            }
            return result;
        };
        return visit(0)[0][budget];
    }
};
