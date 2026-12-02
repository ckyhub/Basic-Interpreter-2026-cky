// TODO: Imply interfaces declared in the Recorder.hpp.
#include "Recorder.hpp"
#include <utility>
#include <iostream>
#include <algorithm>

void Recorder::add(int line, StatementPtr stmt)
{
    recorder_table.insert_or_assign(line, std::move(stmt));
}
void Recorder::remove(int line)
{
    recorder_table.erase(line);
}
//取出对应行号的指令内容
StatementPtr Recorder::get(int line) const noexcept
{
    auto it = recorder_table.find(line);
    return it == recorder_table.end() ? nullptr : it->second;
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