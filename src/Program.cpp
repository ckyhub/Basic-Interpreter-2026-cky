// TODO: Imply interfaces declared in the Program.hpp.
#include "Program.hpp"
#include "utils/Error.hpp"

#include <utility>

Program::Program(): programCounter_(0), programEnd_(true) {}

void Program::addStmt(int line, StatementPtr stmt)
{
    Program::recorder_.add(line, std::move(stmt));
}
void Program::removeStmt(int line)
{
    Program::recorder_.remove(line);
}

//debug：异常时先reset
void Program::run()
{
    programEnd_ = false;
    programCounter_ = 0;

    try {
        while (!programEnd_) {
            programCounter_ = recorder_.nextLine(programCounter_);
            if (programCounter_ == -1) break;
            const auto p = recorder_.get(programCounter_);
            execute(p);
        }
    } catch (const BasicError& e) {
        resetAfterRun();
        throw;
    }

    resetAfterRun();
}
void Program::list() const
{
    Program::recorder_.printLines();
}
void Program::clear()
{
    recorder_.clear();
    vars_.clear();
}


void Program::execute(const StatementPtr& stmt)//函数里面接具体的statement.execute()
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
    //debug:兼容上面的run
    else Program::programCounter_ = line - 1;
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

