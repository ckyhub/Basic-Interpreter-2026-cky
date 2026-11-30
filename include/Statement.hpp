#pragma once

#include <memory>
#include <string>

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

// TODO: Other statement types derived from Statement, e.g., GOTOStatement,
// LetStatement, etc.

class LETStatement : public Statement
{
private:
  std::string var_to_change;
  Expression *exp_;

public:
  LETStatement(std::string varName, Expression* expr, const std::string& originLine): var_to_change(varName), exp_(expr), Statement(originLine){} 
  ~LETStatement() override;

  LETStatement(const LETStatement&) = delete;
  LETStatement& operator=(const LETStatement&) = delete;
  void execute(VarState& state, Program& program) const;
};

class PRINTStatement : public Statement
{
private:
  Expression *exp_;

public:
  PRINTStatement(Expression* expr, const std::string& originLine): exp_(expr), Statement(originLine){} 
  ~PRINTStatement() override;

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
  Expression *left_exp;
  Expression *right_exp;
  char option;
  int goto_line;

public:
  IFStatement(Expression* leftExpr, Expression* rightExpr, char opt, int targetLine, const std::string& originLine)
  : left_exp(leftExpr), right_exp(rightExpr), option(opt), goto_line(targetLine), Statement(originLine) {} //debug:修复了额一个笔误
  ~IFStatement() override;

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
