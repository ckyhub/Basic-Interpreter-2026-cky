#pragma once

#include <map>
#include <memory>//智能指针
#include <vector>

#include "Statement.hpp"

class Recorder {
 public:
  void add(int line, StatementPtr stmt);//插入指令，如果指令行号已经存在，则覆盖
  void remove(int line);
  StatementPtr get(int line) const noexcept;//取出对应行号的指令内容
  bool hasLine(int line) const noexcept;//查询是否有此行号
  void clear() noexcept;//清除所有行
  void printLines() const;//print
  int nextLine(int line) const noexcept;//查找下一行的行号

 private:
  std::map<int, StatementPtr> recorder_table;
};
