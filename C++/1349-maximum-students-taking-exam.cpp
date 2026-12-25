// Time: O((mn)^2)
// Space: O(mn)
// Topic: Bipartite Matching, Graph, Matrix
class Solution {
public:
    int maxStudents(vector<vector<char>>& seats) {
        const int m = seats.size(), n = seats[0].size();
        // Conflicts only join neighboring columns, so odd and even columns form a bipartite graph.
        // Its largest independent set has size seats - maximum matching (Koenig's theorem).
        vector<int> partner(m * n, -1), seen(m * n, -1);
        const function<bool(int, int)> match = [&](int seat, int round) {
            const int row = seat / n, col = seat % n;
            for (int r = max(0, row - 1); r <= min(m - 1, row + 1); ++r) {
                for (int c : {col - 1, col + 1}) {
                    if (c < 0 || c >= n || seats[r][c] == '#') continue;
                    const int other = r * n + c;
                    if (seen[other] == round) continue;
                    seen[other] = round;
                    if (partner[other] < 0 || match(partner[other], round)) {
                        partner[other] = seat;
                        return true;
                    }
                }
            }
            return false;
        };
        int students = 0;
        for (int seat = 0; seat < m * n; ++seat) {
            if (seats[seat / n][seat % n] == '#') continue;
            ++students;
            if (seat % n % 2 == 0 && match(seat, seat)) --students;
        }
        return students;
    }
};
