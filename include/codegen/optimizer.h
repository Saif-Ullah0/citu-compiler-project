#pragma once
#include <string>
#include <vector>
#include <iostream>

class Optimizer {
public:
    Optimizer();
    // Reads IR from input stream, writes optimized IR to output stream
    void optimize(std::istream& irInput, std::ostream& irOutput);

private:
    // Pass 1: Constant Folding
    std::string foldConstants(const std::string& line);

    // Pass 2: Dead Code Elimination
    std::vector<std::string> eliminateDeadCode(const std::vector<std::string>& lines);
};