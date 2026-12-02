#pragma once

#include <optional>
#include <string>
#include <vector>

enum class TokenType {
  // Keywords(指令关键词)
  LET,
  PRINT,
  INPUT,
  END,
  REM,
  GOTO,
  IF,
  THEN,
  RUN,
  LIST,
  CLEAR,
  QUIT,
  HELP,
  // Basic lexical units//变量、数字、注释内容的标识符
  IDENTIFIER,
  NUMBER,
  REMINFO,
  // Operators and symbols//加减乘除、关系判断、（）、‘、’的标识符
  PLUS,
  MINUS,
  MUL,
  DIV,
  EQUAL,
  GREATER,
  LESS,
  LEFT_PAREN,
  RIGHT_PAREN,
  COMMA,
  // Reserved placeholder//未知标识符
  UNKNOWN
};

struct Token {//一个token
  TokenType type{TokenType::UNKNOWN};//成员变量用{}默认就地初始化
  std::string text{};//token的原文string
  int column{0};//原文开始的行号（用于报错定位）
};

class TokenStream {//一个原始语句形成的token流
 public:
  TokenStream() = default;//生成显示默认构造函数
  explicit TokenStream(std::vector<Token>&& tokens);//显示复制构造函数（用&&节省时间、空间）

  std::optional<Token> peek() const;//查看当前cursor_指向的token,但是不移动cursor_（peek窥视，不消费？？）
  std::optional<Token> get();//查看当前cursor_指向的token,移动cursor_
  bool empty() const;//还有没有未读的token
  void reset();//重置cusor_ = 0

  int position() const;//查询当前的cusor_位置
  int size() const;//查询当前tokens_的总数

  void push(Token&& token);//加入一个token
  const std::vector<Token>& data() const;//访问tokens_的接口

 private:
  std::vector<Token> tokens_{};//token序列
  int cursor_{0};//当前token在序列中的位置
};
