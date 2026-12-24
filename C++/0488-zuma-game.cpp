// Time: O(D * L) for D distinct positions explored and board length L
// Space: O(D * L)
// Topic: Breadth-First Search, String
class Solution {
public:
    int findMinStep(string board, string hand) {
        sort(hand.begin(), hand.end());
        if (clearsWithOne(board, hand)) return 1;
        queue<pair<string, string>> frontier;
        unordered_set<string> seen;
        frontier.emplace(board, hand);
        const int balls = hand.size();
        while (!frontier.empty()) {
            const auto [row, held] = frontier.front();
            frontier.pop();
            const int used = balls - held.size();
            // At least one ball must remain for the clearing move.
            if (held.size() < 2) continue;
            for (size_t h = 0; h < held.size(); ++h) {
                if (h > 0 && held[h] == held[h - 1]) continue;
                string rest = held;
                rest.erase(h, 1);
                for (size_t at = 0; at <= row.size(); ++at) {
                    // Inserting on either side of an equal ball gives the same row.
                    if (at > 0 && row[at - 1] == held[h]) continue;
                    string next = insertBall(row, at, held[h]);
                    if (clearsWithOne(next, rest)) return used + 2;
                    if (rest.size() < 2 || !affordable(next, rest)) continue;
                    if (seen.insert(next + '|' + rest).second) frontier.emplace(std::move(next), rest);
                }
            }
        }
        return -1;
    }

private:
    static string insertBall(const string& row, size_t at, char color) {
        string next = row;
        next.insert(at, 1, color);
        // Only the run around the latest contact can have reached three.
        size_t left = at, right = at;
        while (true) {
            const size_t oldLeft = left, oldRight = right;
            const char run = left < right ? next[left - 1] : next[at];
            while (left > 0 && next[left - 1] == run) --left;
            while (right < next.size() && next[right] == run) ++right;
            if (right - left - (oldRight - oldLeft) < 3) return next.erase(oldLeft, oldRight - oldLeft);
            if (left == 0 || right == next.size() || next[left - 1] != next[right]) {
                return next.erase(left, right - left);
            }
        }
    }

    // One ball clears the row iff it completes a central pair and every collision then reaches three.
    static bool clearsWithOne(const string& row, const string& hand) {
        int left = 0, right = static_cast<int>(row.size()) - 1;
        while (left < right) {
            const char color = row[left];
            if (row[right] != color) return false;
            const int oldLeft = left, oldRight = right;
            while (left <= right && row[left] == color) ++left;
            if (left > right) return left - oldLeft == 2 && hand.find(color) != string::npos;
            while (row[right] == color) --right;
            if (left - oldLeft + oldRight - right < 3) return false;
        }
        return false;
    }

    // Balls vanish only in groups of three, so scarce colors need enough help from the hand.
    static bool affordable(const string& row, const string& hand) {
        for (char color : row) {
            if (count(row.begin(), row.end(), color) + count(hand.begin(), hand.end(), color) < 3) return false;
        }
        return true;
    }
};
