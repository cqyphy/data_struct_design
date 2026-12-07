#pragma once
#include "contractor.h"
#include "contact_list.h"
class manager
{
private:
	contact_list contacts;		// 自己写的链表类，代替原来的 std::vector<contractor>
public:
	manager() = default;
	//功能模块
	void build_by_files(std::string filename);
	bool insert();
	contractor* seek(std::string name);		// 链表没有下标，所以返回结点里的数据指针
	void alter_info(std::string name);
	bool drop();
	void output_all();
	void output_one(contractor* p);
};

void main_menu();	// 函数体放到 manager.cpp 里，头文件只留声明，否则两个 .cpp 都包含会重复定义
