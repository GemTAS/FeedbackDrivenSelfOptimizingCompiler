#include "optimizer.h"
#include <map>
#include <set>
#include <iostream>

bool isNumber(const std::string& s) {
    if (s.empty()) return false;
    for (char c : s) if (!isdigit(c) && c != '-') return false;
    return true;
}

void Optimizer::optimize(std::vector<IRInstr>& ir) {
    constantFold(ir);
    deadCodeElimination(ir);
}

void Optimizer::constantFold(std::vector<IRInstr>& ir) {
    std::map<std::string, int> consts;
    for (auto& inst : ir) {
        if (inst.op == "assign" && isNumber(inst.a1)) {
            consts[inst.res] = std::stoi(inst.a1);
        } else if (inst.op == "+" || inst.op == "-" || inst.op == "*" || inst.op == "/" || inst.op == "==" || inst.op == "<") {
            bool a1Const = isNumber(inst.a1) || consts.count(inst.a1);
            bool a2Const = isNumber(inst.a2) || consts.count(inst.a2);
            
            if (a1Const && a2Const) {
                int v1 = isNumber(inst.a1) ? std::stoi(inst.a1) : consts[inst.a1];
                int v2 = isNumber(inst.a2) ? std::stoi(inst.a2) : consts[inst.a2];
                int val = 0;
                if (inst.op == "+") val = v1 + v2;
                if (inst.op == "-") val = v1 - v2;
                if (inst.op == "*") val = v1 * v2;
                if (inst.op == "/") val = v2 != 0 ? v1 / v2 : 0;
                if (inst.op == "==") val = v1 == v2;
                if (inst.op == "<") val = v1 < v2;
                
                inst.op = "assign";
                inst.a1 = std::to_string(val);
                inst.a2 = "";
                consts[inst.res] = val;
            }
        }
    }
}

void Optimizer::deadCodeElimination(std::vector<IRInstr>& ir) {
    bool changed = true;
    while(changed) {
        changed = false;
        std::set<std::string> used;
        for (const auto& inst : ir) {
            if (!inst.a1.empty() && !isNumber(inst.a1)) used.insert(inst.a1);
            if (!inst.a2.empty() && !isNumber(inst.a2)) used.insert(inst.a2);
        }
        
        std::vector<IRInstr> newIr;
        for (const auto& inst : ir) {
            bool isDead = false;
            // if assignment and target is never used
            if (inst.op != "print" && inst.op != "label" && inst.op != "goto" && inst.op != "ifgoto") {
                if (used.find(inst.res) == used.end()) {
                    isDead = true;
                    changed = true;
                }
            }
            if (!isDead) {
                newIr.push_back(inst);
            }
        }
        ir = newIr;
    }
}
