#pragma once
#include "../ir/ir_node.h"
#include <vector>
#include <string>

class Optimizer {
public:
    void optimize(std::vector<IRInstr>& ir);

private:
    void constantFold(std::vector<IRInstr>& ir);
    void deadCodeElimination(std::vector<IRInstr>& ir);
};
