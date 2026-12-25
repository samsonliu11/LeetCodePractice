// Time: O(n!)
// Space: O(n)
// Topic: Backtracking, Bitmask
class Solution {
public:
    int totalNQueens(int n) {
        return place((1 << n) - 1, 0, 0, 0);
    }

private:
    // Attacked columns and both diagonals, seen from the current row.
    int place(int board, int columns, int left, int right) {
        if (columns == board) return 1;
        int count = 0;
        for (int open = board & ~(columns | left | right); open; open &= open - 1) {
            const int queen = open & -open;
            count += place(board, columns | queen, (left | queen) << 1, (right | queen) >> 1);
        }
        return count;
    }
};
