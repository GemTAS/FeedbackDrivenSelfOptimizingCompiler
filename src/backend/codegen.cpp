#include "codegen.h"
#include <fstream>
#include <set>
#include <iostream>

// Helper to sanitize variable names (mostly valid since they are alphanumeric)

void CodeGen::emitC(const std::vector<IRInstr>& ir, const std::string& outFile) {
    std::ofstream out(outFile);
    
    out << "#include <stdio.h>\n";
    out << "extern void prof_hit(const char* label);\n";
    out << "int main() {\n";
    
    // Declare all variables
    std::set<std::string> vars;
    for (const auto& inst : ir) {
        if (!inst.res.empty() && inst.op != "label" && inst.op != "goto" && inst.op != "ifgoto") {
            vars.insert(inst.res);
        }
    }
    for (const auto& v : vars) {
        out << "    long long " << v << " = 0;\n";
    }
    
    for (const auto& inst : ir) {
        out << "    ";
        if (inst.op == "label") {
            out << inst.res << ":\n";
            // Inject profiling
            out << "    prof_hit(\"" << inst.res << "\");\n";
        } else if (inst.op == "goto") {
            out << "goto " << inst.res << ";\n";
        } else if (inst.op == "ifgoto") {
            out << "if (" << inst.a1 << " == " << inst.a2 << ") goto " << inst.res << ";\n";
        } else if (inst.op == "assign") {
            out << inst.res << " = " << inst.a1 << ";\n";
        } else if (inst.op == "print") {
            out << "printf(\"%lld\\n\", (long long)" << inst.a1 << ");\n";
        } else {
            // Arithmetic
            out << inst.res << " = " << inst.a1 << " " << inst.op << " " << inst.a2 << ";\n";
        }
    }
    
    out << "    return 0;\n";
    out << "}\n";
    out.close();
}
