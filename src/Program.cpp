// TODO: Imply interfaces declared in the Program.hpp.
#include "Program.hpp"
#include "utils/Error.hpp"

Program::Program(): programCounter_(0), programEnd_(true) {}

void Program::addStmt(int line, Statement* stmt)
{
    Program::recorder_.add(line, stmt);
}
void Program::removeStmt(int line)
{
    Program::recorder_.remove(line);
}

void Program::run()
{
    //debug:true -> false
    programEnd_ = false;
    while (programEnd_ == false)
    {
        programCounter_ = recorder_.nextLine(programCounter_);
        if (programCounter_ == -1) break;
        const Statement* p = recorder_.get(programCounter_);
        execute(p);   
    }
    resetAfterRun();
}
void Program::list() const
{
    Program::recorder_.printLines();
}
void Program::clear()
{
    resetAfterRun();
    Program::recorder_.clear();
    Program::vars_.clear();
}

void Program::execute(const Statement* stmt)//函数里面接具体的statement.execute()
{
    stmt->execute(vars_, *this);
}

int Program::getPC() const noexcept
{
    return Program::programCounter_;
}
void Program::changePC(int line)
{
    //debug:加上报错处理
    if (!recorder_.hasLine(line)) throw BasicError("LINE NUMBER ERROR");
    else Program::programCounter_ = line;
}
void Program::programEnd()
{
    Program::programEnd_ = true;
}

void Program::resetAfterRun() noexcept
{
    programCounter_ = 0;
    programEnd_ = true;
}

