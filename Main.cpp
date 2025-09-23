
#include <iostream>
#include "Csp_Nqueen.hpp"

int main() {
    CSP_Nqueen problem(4);  // 4x4 N-Queens problem
    if (problem.solve()) {
        std::cout << "Solution found!" << std::endl;
        problem.display_variables();
    } else {
        std::cout << "No solution found!" << std::endl;
    }
    return 0;
}
