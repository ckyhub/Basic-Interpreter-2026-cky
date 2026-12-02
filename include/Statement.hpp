#pragma once

#include <memory>
#include <string>
#include <utility>

#include "Expression.hpp"

class Program;
class VarState;

class Statement {//一条可以直接执行的语句（更正：一条原始的指令）
 public:
  explicit Statement(std::string source);//将原语句显示的转化为已解析的statement对象
  virtual ~Statement() = default;//因为下面有派生的类，用基类的指针释放派生类的对象，需要virtual函数

  virtual void execute(VarState& state, Program& program) const = 0;//传入环境变量与指令控制器，执行指令

  const std::string& text() const noexcept;//用于LIST列出原指令

 private:
  std::string source_;//存储指定的原文
};

using StatementPtr = std::shared_ptr<const Statement>;

// TODO: Other statement types derived from Statement, e.g., GOTOStatement,
// LetStatement, etc.

class LETStatement : public Statement
{
private:
  std::string var_to_change;
  ExpressionPtr exp_;

public:
  LETStatement(std::string varName, ExpressionPtr expr,
               const std::string& originLine)
      : Statement(originLine), var_to_change(varName), exp_(std::move(expr)) {}

  LETStatement(const LETStatement&) = delete;
  LETStatement& operator=(const LETStatement&) = delete;
  void execute(VarState& state, Program& program) const;
};

class PRINTStatement : public Statement
{
private:
  ExpressionPtr exp_;

public:
  PRINTStatement(ExpressionPtr expr, const std::string& originLine)
      : Statement(originLine), exp_(std::move(expr)) {}

  PRINTStatement(const PRINTStatement&) = delete;
  PRINTStatement& operator=(const PRINTStatement&) = delete;
  void execute(VarState& state, Program& program) const;
};

class INPUTStatement : public Statement
{
private:
  std::string variable;

public:
  INPUTStatement(std::string varName ,const std::string& originLine): variable(varName), Statement(originLine){} 

  INPUTStatement(const INPUTStatement&) = delete;
  INPUTStatement& operator=(const INPUTStatement&) = delete;
  void execute(VarState& state, Program& program) const;
};

class GOTOStatement : public Statement
{
private:
  int goto_line;

public:
  GOTOStatement(int targetLine, const std::string& oringinLine): goto_line(targetLine), Statement(oringinLine) {}
  GOTOStatement(const GOTOStatement&) = delete;
  GOTOStatement& operator=(const GOTOStatement&) = delete;
  void execute(VarState& state, Program& program) const;
};

class IFStatement : public Statement
{
private:
  ExpressionPtr left_exp;
  ExpressionPtr right_exp;
  char option;
  int goto_line;

public:
  IFStatement(ExpressionPtr leftExpr, ExpressionPtr rightExpr, char opt,
              int targetLine, const std::string& originLine)
      : Statement(originLine), left_exp(std::move(leftExpr)),
        right_exp(std::move(rightExpr)), option(opt), goto_line(targetLine) {}

  IFStatement(const IFStatement&) = delete;
  IFStatement& operator=(const IFStatement&) = delete;
  void execute(VarState& state, Program& program) const;
};

class REMStatement : public Statement
{
public:
  REMStatement(const std::string& originLine): Statement(originLine) {}
  REMStatement(const REMStatement&) = delete;
  REMStatement& operator=(const REMStatement&) = delete;
  void execute(VarState& state, Program& program) const{};
};

class ENDStatement : public Statement
{
public:
  ENDStatement(const std::string& originLine): Statement(originLine) {}
  ENDStatement(const ENDStatement&) = delete;
  ENDStatement& operator=(const ENDStatement&) = delete;
  void execute(VarState& state, Program& program) const;
};
