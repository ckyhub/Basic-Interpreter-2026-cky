// TODO: Imply interfaces declared in the Recorder.hpp.
#include "Recorder.hpp"
#include <memory>
#include <iostream>
#include <algorithm>

Recorder::~Recorder()
{
    for (auto it = recorder_table.begin(); it != recorder_table.end(); ++it) delete it->second;
}
  //noexcept表示函数异常时不会抛出异常，而是返回特殊值
  //插入指令，如果指令行号已经存在，则覆盖
void Recorder::add(int line, Statement* stmt)
{
    //debug:覆盖的时候要释放原内存
    if (recorder_table.find(line) != recorder_table.end()) delete recorder_table[line];
    recorder_table[line] = stmt;
}
void Recorder::remove(int line)
{
    //debug：先检查是否存在，释放指针的内存
    if (recorder_table.find(line) == recorder_table.end()) return;
    delete recorder_table[line];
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
    //debug:先释放指针
    for (auto it = recorder_table.begin(); it != recorder_table.end(); ++it) delete it->second;
    recorder_table.clear();
}
void Recorder::printLines() const
{
    for (auto it = recorder_table.begin(); it !=  recorder_table.end(); ++it)
    {
        //debug：输出规范
        std::cout << it->second->text() << '\n';
    }
}
//查找下一行的行号
int Recorder::nextLine(int line) const noexcept
{
    auto it = std::upper_bound(recorder_table.begin(), recorder_table.end(), line,
    [](int key, const auto& pair) {return key < pair.first;}
    );

    if (it == recorder_table.end()) return -1;
    else return it->first;
}