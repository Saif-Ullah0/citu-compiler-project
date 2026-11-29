#pragma once
#include <string>
#include <iostream>
#include <vector>
#include <sstream>

class AssemblyGenerator {
public:
    AssemblyGenerator();
    // Reads IR from input stream, writes Assembly to output stream
    void generate(std::istream& irInput, std::ostream& asmOutput);

private:
    // Helper to check if a string is a number (for constant folding)
    bool isNumber(const std::string& s);
    
    // Helper to evaluate simple math (e.g., "10 + 20" -> "30")
    std::string foldConstants(const std::string& left, const std::string& op, const std::string& right);
};