#include <iostream>
#include <memory>
#include <string>

#include "Lexer.hpp"
#include "Parser.hpp"
#include "Program.hpp"
#include "Token.hpp"
#include "utils/Error.hpp"

int main() {
  Lexer lexer;
  Parser parser;
  Program program;//前三个类的声明

  std::string line;
  while (std::getline(std::cin, line)) {//读入一行直到EOF
    if (line.empty()) {
      continue;//空行继续
    }
    try {
      // TODO: The main function.
      TokenStream&& current_ts = lexer.tokenize(line);
      const Token* instruct_kind = current_ts.get();
      TokenType kind = instruct_kind->type;
      if (kind == TokenType::RUN || kind == TokenType::LIST )
      if (kind == TokenType::QUIT) exit(0);
      else if (kind == TokenType::HELP) 
        std::cout << "所有支持的命令及其用法" << '\n';
      else if (kind == TokenType::CLEAR) 
      {

      }
      else if (kind == TokenType::UNKNOWN)
      {

      }
      else 
      {

      }
    }
    catch (const BasicError& e) {
      std::cout << e.message() << "\n";
    }
  }
  return 0;
}