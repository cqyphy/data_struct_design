#pragma once
#include <string>
#include <iostream>
#include "contractor.h"

// 用一条单向链表来保存全部通讯者，把链表的操作都封装在这个类里。
// manager 只管菜单和流程，数据怎么存、怎么排、怎么删都交给它。
//
//        head -> [数据|next] -> [数据|next] -> ... -> NULL
//
class contact_list
{
public:
	contact_list();
	~contact_list();

	void clear();										// 清空链表，释放全部结点
	bool empty() const { return head == nullptr; }
	int size() const { return count; }

	bool add(const contractor& c);						// 按姓氏首字母插入到正确位置
	contractor* find(const std::string& name);			// 按姓名查找，找不到返回 nullptr
	bool has_phone(const std::string& phone) const;		// 电话是否重复（查重用）
	bool drop(const std::string& name);					// 按姓名删除一个结点
	void sort();										// 按首字母重排（改过姓名以后用）
	void print() const;									// 输出全部

private:
	struct node
	{
		contractor data;
		node* next;
	};
	node* head;											// 表头
	int count;											// 结点个数

	static char first_letter(const std::string& name);				// 姓氏拼音首字母
	static bool before(const contractor& a, const contractor& b);	// a 是否应该排在 b 前面
};
