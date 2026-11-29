#pragma once

#include <map>
#include <memory>//智能指针
#include <vector>

#include "Statement.hpp"

class Recorder {
 public:
  ~Recorder();

  //noexcept表示函数异常时不会抛出异常，而是返回特殊值
  void add(int line, Statement* stmt);//插入指令，如果指令行号已经存在，则覆盖
  void remove(int line);
  const Statement* get(int line) const noexcept;//取出对应行号的指令内容
  bool hasLine(int line) const noexcept;//查询是否有此行号
  void clear() noexcept;//清除所有行
  void printLines() const;//print
  int nextLine(int line) const noexcept;//查找下一行的行号

 private:
  // TODO.
  std::map<int, std::unique_ptr<Statement>> recorder_table;//内部可直接执行的指令存储列表
  //类模板std::unique_ptr加管理的对象Statement
};
