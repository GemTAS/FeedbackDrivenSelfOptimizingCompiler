#include "ir_builder.h"

std::vector<IRInstr> IRBuilder::build(const std::vector<Stmt*>& prog) {
    std::vector<IRInstr> ir;
    for (auto* s : prog) {
        if (s) genStmt(s, ir);
    }
    return ir;
}

std::string IRBuilder::genExpr(Expr* e, std::vector<IRInstr>& ir) {
    if (auto* num = dynamic_cast<NumberExpr*>(e)) {
        std::string t = newTemp();
        ir.push_back({"assign", std::to_string(num->value), "", t});
        return t;
    } else if (auto* var = dynamic_cast<VarExpr*>(e)) {
        return var->name;
    } else if (auto* bin = dynamic_cast<BinaryExpr*>(e)) {
        std::string l = genExpr(bin->left, ir);
        std::string r = genExpr(bin->right, ir);
        std::string t = newTemp();
        ir.push_back({bin->op, l, r, t});
        return t;
    }
    return "";
}

void IRBuilder::genStmt(Stmt* s, std::vector<IRInstr>& ir) {
    if (auto* let = dynamic_cast<LetStmt*>(s)) {
        std::string val = genExpr(let->value, ir);
        ir.push_back({"assign", val, "", let->name});
    } else if (auto* ass = dynamic_cast<AssignStmt*>(s)) {
        std::string val = genExpr(ass->value, ir);
        ir.push_back({"assign", val, "", ass->name});
    } else if (auto* prt = dynamic_cast<PrintStmt*>(s)) {
        std::string val = genExpr(prt->value, ir);
        ir.push_back({"print", val, "", ""});
    } else if (auto* whl = dynamic_cast<WhileStmt*>(s)) {
        std::string startLabel = newLabel();
        std::string endLabel = newLabel();
        
        ir.push_back({"label", "", "", startLabel});
        std::string cond = genExpr(whl->condition, ir);
        ir.push_back({"ifgoto", cond, "0", endLabel});
        
        for (auto* bodyStmt : whl->body) {
            genStmt(bodyStmt, ir);
        }
        
        ir.push_back({"goto", "", "", startLabel});
        ir.push_back({"label", "", "", endLabel});
    }
}
