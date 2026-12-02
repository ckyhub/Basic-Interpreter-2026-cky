#pragma once

#include <memory>
#include <optional>//可能存在的行号

#include "Statement.hpp"
#include "Token.hpp"

class ParsedLine {//一条已经解析的语句（包含行号与statement）
 private:
  std::optional<int> line_number_;
  StatementPtr statement_;//此行语句的解析之后的指令的指针

 public:
  void setLine(int line);//外界设置这一已经解析行的行号
  std::optional<int> getLine();//行号接口
  void setStatement(StatementPtr stmt);//外界设置这一已经解析的行的指令的指针
  const StatementPtr& getStatement() const;//指令指针接口
  StatementPtr fetchStatement();//取出指针，转移所有权，然后置空防止误删
};

class Parser {//解析器
 public:
  ParsedLine parseLine(TokenStream& tokens,
                       const std::string& originLine) const;//外界的接口，总函数

 private:
  StatementPtr parseStatement(TokenStream& tokens,
                            const std::string& originLine) const;//解析传入的语句的指令类型，然后调用相应的parse函数，开头函数
  StatementPtr parseLet(TokenStream& tokens, const std::string& originLine) const;//解析Let指令
  StatementPtr parsePrint(TokenStream& tokens,
                        const std::string& originLine) const;//解析Print语句
  StatementPtr parseInput(TokenStream& tokens,
                        const std::string& originLine) const;//解析Input语句
  StatementPtr parseGoto(TokenStream& tokens,
                       const std::string& originLine) const;//解析Goto语句
  StatementPtr parseIf(TokenStream& tokens, const std::string& originLine) const;//解析If语句
  StatementPtr parseRem(TokenStream& tokens, const std::string& originLine) const;//解析Rem语句
  StatementPtr parseEnd(TokenStream& tokens, const std::string& originLine) const;//解析End语句

  ExpressionPtr parseExpression(TokenStream& tokens) const;//方便调用下面的0优先级的表达式解析函数（减少一个传入的参数）
  ExpressionPtr parseExpression(TokenStream& tokens, int precedence) const;//根据优先级（递归调用）解析表达式

  int getPrecedence(TokenType op) const;//查询运算符的优先级
  int parseLiteral(const std::optional<Token>& token) const;//将字符型输入转化为int类型，并且检查是否溢出

  mutable int leftParentCount{0};//记录还未处理的（还未闭合的）“（”数量
};
