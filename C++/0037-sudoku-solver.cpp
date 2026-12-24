// Time: O(9^e) worst case for e empty cells
// Space: O(e)
// Topic: Backtracking, Bitmask
class Solution {
public:
    void solveSudoku(vector<vector<char>>& board) {
        rows_ = cols_ = boxes_ = {};
        vector<int> empty;
        for (int cell = 0; cell < 81; ++cell) {
            const char value = board[cell / 9][cell % 9];
            if (value == '.') {
                empty.push_back(cell);
            } else {
                toggle(cell, 1 << (value - '1'));
            }
        }
        fill(board, empty);
    }

private:
    // Bit d marks digit d + 1 as used.
    array<int, 9> rows_{}, cols_{}, boxes_{};

    void toggle(int cell, int bit) {
        rows_[cell / 9] ^= bit;
        cols_[cell % 9] ^= bit;
        boxes_[cell / 27 * 3 + cell % 9 / 3] ^= bit;
    }

    int candidates(int cell) const {
        return 511 & ~(rows_[cell / 9] | cols_[cell % 9] | boxes_[cell / 27 * 3 + cell % 9 / 3]);
    }

    bool fill(vector<vector<char>>& board, vector<int>& empty) {
        if (empty.empty()) return true;
        // Branch on the most constrained cell; a cell without candidates fails immediately.
        size_t tightest = 0, fewest = 10;
        for (size_t i = 0; i < empty.size() && fewest > 1; ++i) {
            const size_t options = bitset<9>(candidates(empty[i])).count();
            if (options < fewest) {
                fewest = options;
                tightest = i;
            }
        }
        swap(empty[tightest], empty.back());
        const int cell = empty.back();
        empty.pop_back();
        for (int digit = 0; digit < 9; ++digit) {
            if (!(candidates(cell) >> digit & 1)) continue;
            toggle(cell, 1 << digit);
            board[cell / 9][cell % 9] = static_cast<char>('1' + digit);
            if (fill(board, empty)) return true;
            toggle(cell, 1 << digit);
        }
        empty.push_back(cell);
        return false;
    }
};
