#include <iostream>
#include <fstream>

class CSP_Nqueen
{

private:
    int  **board; // boléan variables of positions of queens 
    int length;

    bool check_constraint(int row, int col, int length) const
    {
        int sum_row = 0;
        int sum_col = 0;
        int sum_diag = 0; 
        for (int i = 0; i < length; i++)
        {
            if(i != row){
            sum_row += board[row][i];
            } if (i != col){
                sum_col += board[i][col];
            }


        }

        for (int i = 0; i < length; i++)
        {

                if (row + i < length && (col - i) > 0 && i != 0)
                {
                    sum_diag += board[row + i][col - i];
                }
                if (row - i > 0 && (col + i) < length && i != 0)
                {
                    sum_diag += board[row - i][col + i];
                }
                if (row - i > 0 && (col - i) > 0 && i != 0)
                {
                    sum_diag += board[row - i][col - i];
                }
                if (row + i < length && (col + i) < length && i != 0)
                {
                    sum_diag += board[row + i][col + i];
                }
            }
        if (sum_row == 0 && sum_col == 0 && sum_diag == 0){
            return true;            
        }else{
            return false;
        }
    }
         


public:
    CSP_Nqueen(int n)
    {
      board = new int *[n];
      for (int i = 0; i < n; i++) {
          board[i] = new int[n];
          for (int j = 0; j < n; j++) {
              board[i][j] = 0; // Initialize all cells to 0
          }
      }
      length = n;
      
    };

    void set_value(int row, int col, int value)
    {
        board[row][col] = value;
    };
    int get_value(int row, int col) const
    {
        return board[row][col];
    };

    void display_variables()
    {
        for (int i = 0; i < length; i++)
        {
            for (int j = 0; j < length; j++)
            {
                std::cout << board[i][j] << " ";
            }
            std::cout << std::endl;
        }
    }

   

    bool solve()
    {
        // Iterate over every cell
        for (int i = 0; i < length; i++)
        {
            for (int j = 0; j < length; j++)
            {
                if (board[i][j] == 0)
                { // Find an empty cell
                    // Try numbers from 1 to 9
                  
                        if (check_constraint(i, j, val))
                        {                         // If placing num is valid
                            set_value(i, j, val); // Place the number
                            if (solve())          // Recursively solve the next empty cell
                                return true;
                            set_value(i, j, 0); // Backtrack: reset the cell
                        }
                    }
                    return false; // Once a valid number is placed, exit (like Python’s return)
                }
            }
        }

        return true;
    }

    ~CSP_sudoku() {
        // Destructor logic (if needed)
    };
};