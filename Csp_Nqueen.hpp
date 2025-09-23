#include <iostream>
#include <fstream>

class CSP_Nqueen {
private:
    int** board;
    int length;
    int number_placed_queens = 0;

    bool check_constraint(int row, int col, int length) {
    int sum_row = 0;
    int sum_col = 0;
    int sum_diag1 = 0;
    int sum_diag2 = 0;

    // Check row and column constraints
    for (int i = 0; i < length; i++) {
        if (i != col)
            sum_row += board[row][i]; // Row constraint
        if (i != row)
            sum_col += board[i][col]; // Column constraint
    }

    // Check diagonal constraints
    for (int i = 1; i < length; i++) {  // Starting from 1 to avoid out-of-bounds
        // Main diagonal
        if (row + i < length && col + i < length)
            sum_diag1 += board[row + i][col + i]; // Main diagonal /
        if (row - i >= 0 && col - i >= 0)
            sum_diag1 += board[row - i][col - i]; // Main diagonal /

        // Anti-diagonal
        if (row + i < length && col - i >= 0)
            sum_diag2 += board[row + i][col - i]; // Anti-diagonal \
        
        if (row - i >= 0 && col + i < length)
            sum_diag2 += board[row - i][col + i]; // Anti-diagonal \
        
        }

    // Return true if no queen is attacking this position
    if (sum_row == 0 && sum_col == 0 && sum_diag1 == 0 && sum_diag2 == 0) {
        return true;
    } else {
        return false;
    }
}


public:
    CSP_Nqueen(int n) {
        board = new int* [n];
        for (int i = 0; i < n; i++) {
            board[i] = new int[n];
            for (int j = 0; j < n; j++) {
                board[i][j] = 0; // Initialize all cells to 0
            }
        }
        length = n;
    }

    void set_value(int row, int col, int value) {
        board[row][col] = value;
    }

    int get_value(int row, int col) const {
        return board[row][col];
    }

    void display_variables() {
        for (int i = 0; i < length; i++) {
            for (int j = 0; j < length; j++) {
                std::cout << board[i][j] << " ";
            }
            std::cout << std::endl;
        }
    }

  bool solve(int row = 0, int queens_placed = 0) {
        // Base case: If 4 queens have been placed, return true (solution found)
        if (queens_placed == 4) {
            return true;
        }

        // Try placing a queen in each column of the current row
        for (int col = 0; col < length; col++) {
            if (check_constraint(row, col, length)) {  // Check if the placement is valid
                set_value(row, col, 1);  // Place the queen at (row, col)

                // Recurse to place queens in the next row
                if (solve(row + 1, queens_placed + 1)) {
                    return true;  // If a valid solution is found, return true
                }

                // Backtrack: remove the queen if placing it didn't work
                set_value(row, col, 0);
            }
        }

        return false;  // No valid placement found in this row
    }


    ~CSP_Nqueen() {
        for (int i = 0; i < length; i++) {
            delete[] board[i];
        }
        delete[] board;
    }
};
