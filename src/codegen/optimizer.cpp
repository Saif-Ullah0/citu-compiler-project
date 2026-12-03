#include "codegen/optimizer.h"
#include <sstream>
#include <map>
#include <set>
#include <cctype>

Optimizer::Optimizer() {}

// Helper to check if a string is purely a number
static bool isNumber(const std::string& s) {
    if (s.empty()) return false;
    for (char c : s) {
        if (!isdigit(c)) return false;
    }
    return true;
}

// Pass 1: Constant Folding
std::string Optimizer::foldConstants(const std::string& line) {
    std::istringstream iss(line);
    std::string dest, equals, arg1, op, arg2;
    iss >> dest >> equals >> arg1 >> op >> arg2;

    if (isNumber(arg1) && isNumber(arg2)) {
        int l = std::stoi(arg1);
        int r = std::stoi(arg2);
        int result = 0;
        if (op == "+") result = l + r;
        else if (op == "-") result = l - r;
        else if (op == "*") result = l * r;
        else if (op == "/" && r != 0) result = l / r;
        else return line; // Division by zero or unknown op
        
        return dest + " = " + std::to_string(result);
    }
    return line;
}

// Pass 2: Dead Code Elimination
std::vector<std::string> Optimizer::eliminateDeadCode(const std::vector<std::string>& lines) {
    // Find all variables that are ever used on the RIGHT side of the '='
    std::set<std::string> usedVariables;
    
    for (const auto& line : lines) {
        std::istringstream iss(line);
        std::string dest, equals, arg1, op, arg2;
        iss >> dest >> equals >> arg1 >> op >> arg2;
        
        if (!arg1.empty()) usedVariables.insert(arg1);
        if (!arg2.empty()) usedVariables.insert(arg2);
    }

    // Now check which lines are safe to remove
    std::vector<std::string> optimizedLines;
    for (const auto& line : lines) {
        std::istringstream iss(line);
        std::string dest, equals, arg1, op, arg2;
        iss >> dest >> equals >> arg1 >> op >> arg2;

        // If the destination is a temporary variable (t1, t2...) and it's NEVER used again, drop it.
        bool isTemp = (dest.length() > 1 && dest[0] == 't' && isdigit(dest[1]));
        if (isTemp && usedVariables.find(dest) == usedVariables.end()) {
            continue; // Skip adding this line (Dead Code)
        }
        optimizedLines.push_back(line);
    }
    return optimizedLines;
}

void Optimizer::optimize(std::istream& irInput, std::ostream& irOutput) {
    std::vector<std::string> lines;
    std::string line;

    // 1. Read all lines and apply Constant Folding
    while (std::getline(irInput, line)) {
        if (line.empty()) continue;
        lines.push_back(foldConstants(line));
    }

    // 2. Apply Dead Code Elimination
    std::vector<std::string> optimizedLines = eliminateDeadCode(lines);

    // 3. Write to output
    irOutput << "; --- Optimized IR ---\n";
    for (const auto& l : optimizedLines) {
        irOutput << l << "\n";
    }
}