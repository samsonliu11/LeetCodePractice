// Time: O(n log n + q * (n + e)) for e distinct edges
// Space: O(n + e)
// Topic: Two Pointers, Counting, Graph, Sorting
class Solution {
public:
    vector<int> countPairs(int n, vector<vector<int>>& edges, vector<int>& queries) {
        vector<int> degree(n + 1);
        vector<pair<int, int>> links;
        links.reserve(edges.size());
        for (const auto& edge : edges) {
            ++degree[edge[0]];
            ++degree[edge[1]];
            links.push_back(minmax({edge[0], edge[1]}));
        }
        sort(links.begin(), links.end());
        // Distinct adjacent pairs as (degree sum, shared edges).
        vector<pair<int, int>> adjacent;
        for (size_t i = 0, j = 0; i < links.size(); i = j) {
            while (j < links.size() && links[j] == links[i]) ++j;
            adjacent.emplace_back(degree[links[i].first] + degree[links[i].second],
                                  static_cast<int>(j - i));
        }
        vector<int> sorted(degree.begin() + 1, degree.end());
        sort(sorted.begin(), sorted.end());
        vector<int> answers;
        for (const int query : queries) {
            int total = 0;
            for (int low = 0, high = n - 1; low < high;) {
                if (sorted[low] + sorted[high] > query) {
                    total += high - low;
                    --high;
                } else {
                    ++low;
                }
            }
            // Shared edges are counted twice in the degree sum, which only matters for neighbours.
            for (const auto& [sum, shared] : adjacent) total -= sum > query && sum - shared <= query;
            answers.push_back(total);
        }
        return answers;
    }
};
