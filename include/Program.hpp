#pragma once

#include <memory>

#include "Recorder.hpp"
#include "VarState.hpp"

class Statement;

class Program {//指令与变量的总管理器
 public:
  Program();

  void addStmt(int line, StatementPtr stmt);
  void removeStmt(int line);

  void run();
  void list() const;
  void clear();

  void execute(const StatementPtr& stmt);//函数里面接具体的statement.execute()

  int getPC() const noexcept;
  void changePC(int line);
  void programEnd();

 private:
  Recorder recorder_;
  VarState vars_;
  int programCounter_ = 0;
  bool programEnd_;

  void resetAfterRun() noexcept;
};
