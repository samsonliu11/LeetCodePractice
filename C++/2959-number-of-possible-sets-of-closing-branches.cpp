// Time: O(2^n * n^2 + r) for r roads
// Space: O(n^3)
// Topic: Shortest Path, Bitmask, Enumeration
class Solution {
public:
    int numberOfSets(int n, int maxDistance, vector<vector<int>>& roads) {
        size_ = n;
        limit_ = maxDistance;
        for (auto& row : road_) row.fill(kFar);
        for (const auto& road : roads) {
            int& best = road_[road[0]][road[1]];
            best = road_[road[1]][road[0]] = min(best, road[2]);
        }
        return count(0, {}, {});
    }

private:
    static constexpr int kFar = 1e8;
    using Table = array<array<int, 10>, 10>;

    // distance holds exact shortest paths inside the kept branches.
    int count(int branch, const vector<int>& kept, const Table& distance) const {
        if (branch == size_) {
            for (const int a : kept) {
                for (const int b : kept) {
                    if (distance[a][b] > limit_) return 0;
                }
            }
            return 1;
        }
        int total = count(branch + 1, kept, distance);
        Table wider = distance;
        for (const int a : kept) {
            int best = kFar;
            for (const int b : kept) best = min(best, distance[a][b] + road_[b][branch]);
            wider[a][branch] = wider[branch][a] = best;
        }
        for (const int a : kept) {
            for (const int b : kept) {
                wider[a][b] = min(wider[a][b], wider[a][branch] + wider[branch][b]);
            }
        }
        wider[branch][branch] = 0;
        vector<int> more = kept;
        more.push_back(branch);
        return total + count(branch + 1, more, wider);
    }

    int size_ = 0, limit_ = 0;
    Table road_{};
};
