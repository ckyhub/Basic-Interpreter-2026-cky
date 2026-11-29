#pragma once

#include <memory>
#include <string>

class VarState;//下面要用到const VarState&

class Expression {//一个表达树上面的节点
 public:
  virtual ~Expression() = default;
  virtual int evaluate(const VarState& state) const = 0;
};

class ConstExpression : public Expression {//节点为constexp
 public:
  explicit ConstExpression(int value);
  ~ConstExpression() = default;
  int evaluate(const VarState& state) const override;//用当前的变量表求出此节点的值

 private:
  int value_;//直接存值
};

class VariableExpression : public Expression {
 public:
  explicit VariableExpression(std::string name);
  ~VariableExpression() = default;
  int evaluate(const VarState& state) const override;

 private:
  std::string name_;//存变量的名称
};

class CompoundExpression : public Expression {
 public:
  CompoundExpression(Expression* left, char op, Expression* right);
  ~CompoundExpression();
  int evaluate(const VarState& state) const override;

 private:
  Expression* left_;//左节点的地址
  Expression* right_;//右节点的地址
  char op_;//运算符号
};
