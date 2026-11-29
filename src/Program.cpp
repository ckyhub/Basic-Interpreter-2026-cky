// TODO: Imply interfaces declared in the Program.hpp.
#include "include/Program.hpp"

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
    programEnd_ = true;
    while (programEnd_ == true)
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
    Program::programCounter_ = line;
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

