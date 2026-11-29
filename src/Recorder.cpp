// TODO: Imply interfaces declared in the Recorder.hpp.
#include "include/Recorder.hpp"
#include <memory>
#include <iostream>
#include <algorithm>

  //noexcept表示函数异常时不会抛出异常，而是返回特殊值
  //插入指令，如果指令行号已经存在，则覆盖
void Recorder::add(int line, Statement* stmt)
{
    recorder_table[line] = static_cast<std::unique_ptr<Statement>>(stmt);
}
void Recorder::remove(int line)
{
    //if (recorder_table.find(line) == recorder_table.end()) return;
    recorder_table.erase(line);
}
//取出对应行号的指令内容
const Statement* Recorder::get(int line) const noexcept
{
    auto it = recorder_table.find(line);
    return static_cast<const Statement*>(it->second);
}
//查询是否有此行号
bool Recorder::hasLine(int line) const noexcept
{
    if (recorder_table.find(line) == recorder_table.end()) return false;
    return true;
}
//清除所有行
void Recorder::clear() noexcept
{
    recorder_table.clear();
}
void Recorder::printLines() const
{
    for (auto it = recorder_table.begin(); it !=  recorder_table.end(); ++it)
    {
        std::cout << it->first << ' ' << *it->second << '\n';
    }
}
//查找下一行的行号
int Recorder::nextLine(int line) const noexcept
{
    auto it = std::upper_bound(recorder_table.begin(), recorder_table.end(), line,
    [](const auto& pair, int key) {return pair.first < key;}
    );

    if (it == recorder_table.end()) return -1;
    else return it->first;
}