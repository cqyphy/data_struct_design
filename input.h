#pragma once
#include <iostream>
#include <cstdlib>

// ============================================================================
//  input.h —— 统一的键盘输入小工具（纯头文件，全部 inline，不产生重复定义）
//
//  为什么要有这个文件？
//    原程序混用了 std::cin >> 和 std::getline，>> 会把回车 '\n' 留在缓冲区里，
//    导致后面本该读姓名的 getline 直接读到空串；而且输入非数字时 cin 进入
//    失败状态，循环会原地死转（菜单打印个不停）。
//    这里统一改成"一律按整行读入 + 自己解析"，从根上避开这两个坑。
// ============================================================================

// 读入一整行（最多 size-1 个字符），去掉行尾的回车。
// 返回 false 表示输入已结束（用户按了 Ctrl+Z / 输入被重定向读完），上层据此退出。
inline bool readLine(char* buf, int size)
{
    if (buf == nullptr || size <= 0) return false;
    buf[0] = '\0';
    if (!std::cin.getline(buf, size)) {
        if (std::cin.eof()) {          // 输入流结束
            std::cin.clear();
            return false;
        }
        std::cin.clear();              // 这一行太长被截断：清掉失败标志
        std::cin.ignore(4096, '\n');   // 丢弃本行剩余字符
        return true;                   // 截断出来的部分仍然交给上层用
    }
    return true;
}

// 读一个整数：只接受"整行就是一个整数"的输入，其余一律判为非法
inline bool readInt(int& value)
{
    char line[64];
    if (!readLine(line, sizeof(line))) return false;
    if (line[0] == '\0') return false;

    char* end = nullptr;
    long v = std::strtol(line, &end, 10);
    if (end == line) return false;                       // 一个数字都没有
    while (*end == ' ' || *end == '\t' || *end == '\r') ++end;
    if (*end != '\0') return false;                      // 数字后面还有垃圾字符
    value = static_cast<int>(v);
    return true;
}

// 读 y/n 确认，返回 false 表示输入结束
inline bool readConfirm(bool& yes)
{
    char line[16];
    if (!readLine(line, sizeof(line))) return false;
    yes = (line[0] == 'y' || line[0] == 'Y');
    return true;
}
