//以下是DeepSeek以及ChatGPT的对话记录
// https://chat.deepseek.com/share/99iqg841ds3h2g67ux
// https://chat.deepseek.com/share/ip58n069gdh89aut2f
// https://chat.deepseek.com/share/4joeenk53d737sump4
// https://chatgpt.com/s/cx_6b0d8d543b6c8191a8797358e7348601
// https://chatgpt.com/s/cx_6b0d8d59c9708191aa9875b17d94666b
// https://chatgpt.com/s/cx_6b0d8d5dc96c8191b5ac7ad19d7ece99
// https://chatgpt.com/s/cx_6b0d8d62ee008191af60c9478d22f9b8
// https://chatgpt.com/s/cx_6b0d8d66e9488191ad4d8bbc6d81dd4a
// https://chatgpt.com/share/6b0d8eea-31c0-83ea-b879-fd6351dd625c
// https://chatgpt.com/share/6b0d8f0e-f1a8-83ea-83af-32b1cd36ad8b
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
      TokenStream current_ts = lexer.tokenize(line);//切出当前的token流
      const auto first = current_ts.peek();//先peek第一个token
      if (!first) {
        continue;  // 例如只输入了空格
      }
      const TokenType kind = first->type;
            
      if (kind == TokenType::QUIT) return 0;//智能指针自动释放
      else if (kind == TokenType::HELP) {
        std::cout << "RUN 执行程序，LIST 列出程序，CLEAR 清除程序和变量，"
                     "QUIT 退出，HELP 显示帮助\n"
                     "程序语句：REM、LET、PRINT、INPUT、END、GOTO、IF\n"
                     "LET、PRINT、INPUT 可以直接执行\n";
      }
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