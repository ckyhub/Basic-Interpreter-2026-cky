#pragma once

#include <string>

#include "Token.hpp"

class Lexer {//tokenstream切分器类
 public:
  TokenStream tokenize(const std::string& line) const;//总切分函数

 private://辅助函数
  static bool isLetterChar(char ch) noexcept;//判断这个字符是不是letter
  static bool isNumberChar(char ch) noexcept;//判断这个字符是不是number
  static TokenType matchKeyword(const std::string& text) noexcept;//用第一个token匹配指令关键词
};
