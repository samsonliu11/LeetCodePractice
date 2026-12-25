// Time: O(a * (n + q)) for alphabet size a
// Space: O(a * n)
// Topic: Prefix Sum, String, Counting
class Solution {
public:
    vector<bool> canMakePalindromeQueries(string s, vector<vector<int>>& queries) {
        const int n = s.size(), half = n / 2;
        // Compare the left half with the mirrored right half.
        using Count = array<int, 26>;
        vector<Count> left(half + 1), right(half + 1);
        vector<int> wrong(half + 1);
        for (int i = 0; i < half; ++i) {
            const char x = s[i], y = s[n - 1 - i];
            left[i + 1] = left[i];
            right[i + 1] = right[i];
            ++left[i + 1][x - 'a'];
            ++right[i + 1][y - 'a'];
            wrong[i + 1] = wrong[i] + (x != y);
        }
        vector<bool> answer;
        answer.reserve(queries.size());
        for (const auto& query : queries) {
            const int a = query[0], b = query[1] + 1, c = n - 1 - query[3], d = n - query[2];
            const int low = max(a, c), high = max(low, min(b, d));
            // Positions outside both windows are fixed.
            const int first = min(a, c), last = max(b, d);
            bool good = wrong[first] == 0 && wrong[half] == wrong[last];
            if (min(b, d) < low) good = good && wrong[low] == wrong[min(b, d)];
            // Letters of [from, to) minus those in the overlap [low, high).
            const auto part = [&](const vector<Count>& sum, int from, int to, int letter) {
                return sum[to][letter] - sum[from][letter];
            };
            for (int letter = 0; good && letter < 26; ++letter) {
                const int overlapLeft = part(left, low, high, letter), overlapRight = part(right, low, high, letter);
                // Movable letters remaining after covering the positions the other side cannot change.
                const int spareLeft = part(left, a, b, letter) - (part(right, a, b, letter) - overlapRight);
                const int spareRight = part(right, c, d, letter) - (part(left, c, d, letter) - overlapLeft);
                good = spareLeft >= 0 && spareLeft == spareRight;
            }
            answer.push_back(good);
        }
        return answer;
    }
};
