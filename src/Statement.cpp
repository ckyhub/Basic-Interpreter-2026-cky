#include "Statement.hpp"

#include <iostream>
#include <limits>
#include <sstream>
#include <utility>

#include "Program.hpp"
#include "VarState.hpp"
#include "utils/Error.hpp"

Statement::Statement(std::string source) : source_(std::move(source)) {}

const std::string& Statement::text() const noexcept { return source_; }

// TODO: Imply interfaces declared in the Statement.hpp.
LETStatement::~LETStatement() {delete exp_;}

void LETStatement::execute(VarState& state, Program&) const
{
    const int tmp = exp_->evaluate(state);
    state.setValue(var_to_change, tmp);
}


PRINTStatement::~PRINTStatement() {delete exp_;}

void PRINTStatement::execute(VarState& state, Program&) const
{
    int tmp = exp_->evaluate(state);
    std::cout << tmp << '\n';
}

//debug：处理不符合要求
void INPUTStatement::execute(VarState& state, Program&) const
{
    std::cout << " ? ";
    std::string line;

    while (std::getline(std::cin, line)) {
        std::istringstream input(line);
        int value;
        char extra;

        if ((input >> value) && !(input >> extra)) {
            state.setValue(variable, value);
            return;
        }

        std::cout << "INVALID NUMBER\n ? ";
    }
}


void GOTOStatement::execute(VarState& state, Program& pro) const
{
    pro.changePC(goto_line);
}


IFStatement::~IFStatement() {delete left_exp; delete right_exp;}

void IFStatement::execute(VarState& state, Program& pro) const
{
    int tmp1 = left_exp->evaluate(state);
    int tmp2 = right_exp->evaluate(state);
    if (option == '=' && tmp1 == tmp2) 
    {
        pro.changePC(goto_line);
        return;
    } 
    if (option == '<' && tmp1 < tmp2) 
    {
        pro.changePC(goto_line);
        return;
    } 
    if (option == '>' && tmp1 > tmp2) 
    {
        pro.changePC(goto_line);
        return;
    } 
}


void ENDStatement::execute(VarState& state, Program& pro) const
{
    pro.programEnd();
}