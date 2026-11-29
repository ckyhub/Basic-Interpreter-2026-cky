#pragma once

#include <stdexcept>
#include <string>

class BasicError : public std::runtime_error {//派生自定义的报错类型
 public:
  explicit BasicError(std::string&& message);//用message构造

  const std::string& message() const noexcept;//message_的接口

 private:
  std::string message_;
};
