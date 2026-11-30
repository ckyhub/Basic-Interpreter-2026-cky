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
  Program program;//包含一个Recorder与一个Varstate对象
  //前三个类的声明并且声明对象

  std::string line;
  while (std::getline(std::cin, line)) {//读入一行直到EOF
    if (line.empty()) {
      continue;//空行继续
    }
    try {
      // TODO: The main function.
      TokenStream current_ts = lexer.tokenize(line);
      const Token* first = current_ts.peek();
      if (!first) {
        continue;  // 例如只输入了空格
      }
      const TokenType kind = first->type;
            
      if (kind == TokenType::QUIT)
      {
        //debug：QUIT时没有释放内存
        program.clear();
        exit(0);
      }
      else if (kind == TokenType::HELP) std::cout << "所有支持的命令及其用法" << '\n';
      else if (kind == TokenType::CLEAR) program.clear();
      else if (kind == TokenType::LIST) program.list();
      else if (kind == TokenType::RUN) program.run();
      else 
      {
        ParsedLine tmp = parser.parseLine(current_ts, line);
        if (tmp.getLine().has_value())
        {
          int line_num = tmp.getLine().value();
          if (tmp.getStatement() == nullptr)
            program.removeStmt(line_num);
          else program.addStmt(line_num, tmp.fetchStatement());
        }
        else program.execute(tmp.getStatement());
      }
    }
    catch (const BasicError& e) {
      std::cout << e.message() << "\n";
    }
  }
  return 0;
}