#pragma once

#include <memory>
#include <string>

#include "Expression.hpp"

class Program;
class VarState;

class Statement {//一条可以直接执行的语句
 public:
  explicit Statement(std::string source);//将原语句显示的转化为已解析的statement对象
  virtual ~Statement() = default;//因为下面有派生的类，用基类的指针释放派生类的对象，需要virtual函数

  virtual void execute(VarState& state, Program& program) const = 0;//传入环境变量与指令控制器，执行指令

  const std::string& text() const noexcept;//用于LIST列出原指令

 private:
  std::string source_;//存储指定的原文
};

// TODO: Other statement types derived from Statement, e.g., GOTOStatement,
// LetStatement, etc.
class REMStatement : public Statement
{
public:
  void execute(VarState& state, Program& program) const 
  {

  }

};

class INPUT : public Statement
{
public:
  void execute(VarState& state, Program& program) const 
  {
    
  }
};
