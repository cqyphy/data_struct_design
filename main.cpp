#include "manager.h"
#include "input.h"

#include <iostream>
#include <cstring>
#include <windows.h>      // SetConsoleOutputCP / SetConsoleCP：让控制台正确显示中文

// ============================================================================
//  main.cpp —— 只负责"主控菜单"和调用 manager 的功能函数
//  界面和数据处理分开写，是老师常问的一个点（模块化/分层）
// ============================================================================

static void printMenu()
{
    std::cout << "\n================ 通讯录管理系统 ================\n"
              << "  1. 建立通讯录（从文件读入，按姓氏首字母排序）\n"
              << "  2. 插入通讯者（自动检查重复）\n"
              << "  3. 按姓名查询\n"
              << "  4. 修改通讯者信息\n"
              << "  5. 删除通讯者\n"
              << "  6. 输出全部通讯者信息\n"
              << "  7. 保存通讯录到文件\n"
              << "  8. 退出系统\n"
              << "================================================\n"
              << "请选择(1-8)：";
    // ====== 留给你自己写的扩展（见说明文档第五节）======
    // 想加"模糊查询""按手机号查询"，就在这里加一行菜单，例如
    //     << "  9. 按手机号查询\n"
    // 然后在下面 switch 里加 case 9 调用 manager 的新函数即可。
}

// 读一个姓名之类的参数，空串判为非法并返回 false
static bool readArg(char* buf, int size, const char* tip)
{
    std::cout << tip;
    if (!readLine(buf, size)) return false;
    if (buf[0] == '\0') {
        std::cout << "输入不能为空。\n";
        return false;
    }
    return true;
}

// 读一个文件名，直接回车就用默认的 contacts.txt
static bool readFileName(char* buf, int size)
{
    if (!readLine(buf, size)) return false;
    if (buf[0] == '\0') {
        // 手动拷贝默认文件名（不用 strcpy，MSVC 会报"C4996 不安全函数"）
        const char* def = "contacts.txt";
        int i = 0;
        while (def[i] != '\0' && i < size - 1) { buf[i] = def[i]; ++i; }
        buf[i] = '\0';
    }
    return true;
}

int main()
{
    // 源码和数据文件都是 UTF-8，这里把控制台的输入输出代码页也设成 UTF-8，
    // 否则中文会显示成乱码。（这是 Windows 控制台的老问题，老师可能会问）
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    std::cout << "欢迎使用通讯录管理系统\n";

    manager m;
    bool running = true;

    while (running) {
        printMenu();

        int choice = 0;
        if (!readInt(choice)) {
            if (std::cin.eof()) {              // 输入被重定向读完 / Ctrl+Z
                std::cout << "\n输入结束，程序退出。\n";
                break;
            }
            std::cout << "无效输入，请输入 1~8 的数字。\n";
            continue;
        }

        switch (choice) {
        case 1: {
            char filename[256];
            std::cout << "请输入数据文件名（直接回车用 contacts.txt）：";
            if (!readFileName(filename, sizeof(filename))) { running = false; break; }
            m.loadFromFile(filename);
            break;
        }
        case 2:
            m.insertContact();
            break;
        case 3: {
            char name[contractor::NAME_LEN];
            if (!readArg(name, sizeof(name), "请输入要查询的姓名：")) break;
            m.searchByName(name);
            break;
        }
        case 4: {
            char name[contractor::NAME_LEN];
            if (!readArg(name, sizeof(name), "请输入要修改的通讯者姓名：")) break;
            m.modifyContact(name);
            break;
        }
        case 5: {
            char name[contractor::NAME_LEN];
            if (!readArg(name, sizeof(name), "请输入要删除的通讯者姓名：")) break;
            m.deleteContact(name);
            break;
        }
        case 6:
            m.printAll();
            break;
        case 7: {
            char filename[256];
            std::cout << "请输入要保存到的文件名（直接回车用 contacts.txt）：";
            if (!readFileName(filename, sizeof(filename))) { running = false; break; }
            m.saveToFile(filename);
            break;
        }
        case 8: {
            std::cout << "退出前是否把通讯录保存到文件？(y/n)：";
            bool yes = false;
            if (readConfirm(yes) && yes) {
                char filename[256];
                std::cout << "文件名（直接回车用 contacts.txt）：";
                if (readFileName(filename, sizeof(filename))) m.saveToFile(filename);
            }
            std::cout << "再见！\n";
            running = false;
            break;
        }
        default:
            std::cout << "无效选项，请输入 1~8。\n";
            break;
        }
    }
    return 0;      // m 在这里析构，链表内存自动全部释放
}
