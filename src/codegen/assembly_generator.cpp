#include "codegen/assembly_generator.h"
#include <cstdlib>

AssemblyGenerator::AssemblyGenerator() {}

bool AssemblyGenerator::isNumber(const std::string& s) {
    if (s.empty()) return false;
    for (char c : s) {
        if (!isdigit(c)) return false;
    }
    return true;
}

std::string AssemblyGenerator::foldConstants(const std::string& left, const std::string& op, const std::string& right) {
    int l = std::stoi(left);
    int r = std::stoi(right);
    int result = 0;
    if (op == "+") result = l + r;
    else if (op == "-") result = l - r;
    else if (op == "*") result = l * r;
    else if (op == "/" && r != 0) result = l / r;
    return std::to_string(result);
}

void AssemblyGenerator::generate(std::istream& irInput, std::ostream& asmOutput) {
    std::string line;
    asmOutput << "; --- Generated Assembly (x86 pseudo) ---\n";
    asmOutput << "; Slightly Optimized (Constant Folding Applied)\n\n";

    while (std::getline(irInput, line)) {
        if (line.empty()) continue;

        std::istringstream iss(line);
        std::string dest, equals, arg1, op, arg2;
        iss >> dest >> equals >> arg1 >> op >> arg2;

        // If it's a math operation
        if (op == "+" || op == "-" || op == "*" || op == "/") {
            // OPTIMIZATION: Constant Folding
            if (isNumber(arg1) && isNumber(arg2)) {
                std::string foldedValue = foldConstants(arg1, op, arg2);
                asmOutput << "; Optimized: " << line << " -> " << dest << " = " << foldedValue << "\n";
                asmOutput << "MOV " << dest << ", " << foldedValue << "\n";
            } else {
                // Normal assembly generation
                asmOutput << "MOV eax, " << arg1 << "\n";
                if (op == "+") asmOutput << "ADD eax, " << arg2 << "\n";
                else if (op == "-") asmOutput << "SUB eax, " << arg2 << "\n";
                else if (op == "*") asmOutput << "IMUL eax, " << arg2 << "\n";
                else if (op == "/") asmOutput << "IDIV eax, " << arg2 << "\n";
                asmOutput << "MOV " << dest << ", eax\n";
            }
        } 
        // If it's a simple assignment (e.g., x = t1)
        else if (!arg2.empty() && arg2 != "") {
             // Handled above, but just in case
        } else {
            asmOutput << "MOV " << dest << ", " << arg1 << "\n";
        }
    }
}