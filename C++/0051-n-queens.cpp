// Time: O(n!)
// Space: O(n) auxiliary beyond the returned boards
// Topic: Backtracking, Bitmask
class Solution {
public:
    vector<vector<string>> solveNQueens(int n) {
        vector<vector<string>> boards;
        vector<string> board(n, string(n, '.'));
        place(board, 0, 0, 0, 0, boards);
        return boards;
    }

private:
    // falling and rising hold attacked diagonals, shifted to line up with the current row.
    static void place(vector<string>& board, int row, int columns, int falling, int rising,
                      vector<vector<string>>& boards) {
        const int n = board.size();
        if (row == n) {
            boards.push_back(board);
            return;
        }
        for (int col = 0; col < n; ++col) {
            const int bit = 1 << col;
            if ((columns | falling | rising) & bit) continue;
            board[row][col] = 'Q';
            place(board, row + 1, columns | bit, (falling | bit) << 1, (rising | bit) >> 1, boards);
            board[row][col] = '.';
        }
    }
};
