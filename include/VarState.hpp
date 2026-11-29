#pragma once

#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

class VarState {//变量池
 public:
  void setValue(const std::string& name, int value);//加入变量
  int getValue(const std::string& name) const;//询问变量的值
  void clear();//清空变量

 private:
  std::unordered_map<std::string, int> values_;//变量名-变量值池
};
