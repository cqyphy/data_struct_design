#include "manager.h"
#include <fstream>
#include <iostream>
#include <sstream>

void main_menu() {
	std::cout << "contractor manager" << std::endl
		<< "1.build address book from file" << std::endl
		<< "2.insert a contractor" << std::endl
		<< "3.seek contractor by name" << std::endl
		<< "4.alter contractor's infomation" << std::endl
		<< "5.delete contractor" << std::endl
		<< "6.output all contractors' infomation" << std::endl
		<< "7.output one contractor's infomation" << std::endl
		<< "8.exit" << std::endl;
}

//文件里必须以'|'为分隔符
void manager::build_by_files(std::string filename) {
	std::ifstream in;
	in.open(filename);
	if (!in.is_open())
	{
		std::cout << "No such file" << std::endl;
		return;
	}
	std::string str;
	int loaded = 0, dup = 0;
	while (std::getline(in, str))
	{
		if (!str.empty() && str[str.size() - 1] == '\r') str.erase(str.size() - 1);	//去掉 Windows 换行留下的 '\r'
		if (str.empty()) continue;														//跳过空行
		std::stringstream ss(str);
		std::string name, phone, qq, wechat, email;
		std::getline(ss, name, '|');
		std::getline(ss, phone, '|');
		std::getline(ss, qq, '|');
		std::getline(ss, wechat, '|');
		std::getline(ss, email, '|');
		if (name.empty() || phone.empty()) continue;			//缺姓名或电话的行不算有效数据
		if (contacts.find(name) != nullptr)						//同名的不要重复加进来
		{
			++dup;
			continue;
		}
		contacts.add(contractor(name, phone, qq, wechat, email));	//add 会按首字母插到正确的位置
		++loaded;
	}
	std::cout << "loaded " << loaded << " contractor(s), " << dup << " duplicated skipped, total "
		<< contacts.size() << std::endl;
}

bool manager::insert() {
	std::string name, phone, qq, wechat, email;
	std::cout << "input contractor's name:" << std::endl;
	std::getline(std::cin, name);
	contractor* p = seek(name);
	if (p != nullptr) {//第一次查重判别
		std::cout << "same name contractor exist, still add?(y/n)" << std::endl;
		std::string answer;
		std::cin >> answer;
		std::cin.get();				//吃掉 cin>> 留在缓冲区里的回车，不然后面的 getline 会读到空行
		if (answer == "n" || answer == "N") return false;
	}
	std::cout << "input contractor's phone number:" << std::endl;
	std::getline(std::cin, phone);
	if (contacts.has_phone(phone))//第二次查重判别：和所有记录比，不是只跟同名的那一条比
	{
		std::cout << "same phone number!! ending this operation" << std::endl;
		return false;
	}
	std::cout << "input contractor's qq number:" << std::endl;
	std::getline(std::cin, qq);
	std::cout << "input contractor's wechat number:" << std::endl;
	std::getline(std::cin, wechat);
	std::cout << "input contractor's email:" << std::endl;
	std::getline(std::cin, email);
	contacts.add(contractor(name, phone, qq, wechat, email));
	return true;
}

//按姓名查找：找到就返回这条记录，找不到返回空指针（原来返回的是 vector 的下标 -1）
contractor* manager::seek(std::string name) {
	return contacts.find(name);
}

void manager::alter_info(std::string name) {
	contractor* p = seek(name);
	if (p == nullptr)
	{
		std::cout << "no such contractor" << std::endl;
		return;
	}
	bool alter_cyc = true;
	while (alter_cyc)
	{
		std::cout << "choose you want to alter:" << std::endl
			<< "1.name" << std::endl
			<< "2.phone number" << std::endl
			<< "3.qq number" << std::endl
			<< "4.wechat number" << std::endl
			<< "5.email" << std::endl
			<< "6.exit" << std::endl;
		int choose;
		if (!(std::cin >> choose))			//输入的不是数字时把 cin 恢复过来，否则会一直循环
		{
			std::cin.clear();
			std::cin.ignore(1024, '\n');
			std::cout << "invalid input" << std::endl;
			continue;
		}
		if (choose == 6) break;				//原来 6 走到 default 里，alter_cyc 没改，停不下来
		std::cout << "alter to:" << std::endl;
		std::string alter_info;
		std::cin >> alter_info;
		switch (choose)
		{
		case 1:
			p->altername(alter_info);
			contacts.sort();				//姓名变了，结点在链表里的位置也要重新排
			break;
		case 2:
			p->alterphone(alter_info);
			break;
		case 3:
			p->alterqq(alter_info);
			break;
		case 4:
			p->alterwechat(alter_info);
			break;
		case 5:
			p->alteremail(alter_info);
			break;
		default:
			std::cout << "no such choice" << std::endl;
			break;
		}
	}
}

bool manager::drop() {
	std::cout << "input the name of the contractor that you want to delete:" << std::endl;
	std::string name;
	std::cin >> name;
	contractor* p = seek(name);
	if (p == nullptr)						//原来没判断就往下走，访问会越界
	{
		std::cout << "no such contractor" << std::endl;
		return false;
	}
	std::cout << "infomation:" << std::endl 
		<< *p << std::endl
		<< "delete this contrator?(y/n)" << std::endl;
	char tmp;
	std::cin >> tmp;
	if (tmp == 'Y' || tmp == 'y')
	{
		contacts.drop(name);
		return true;
	}
	else return false;
}

void manager::output_all() {
	std::cout << "all contractors:" << std::endl
		<< "name\tphone number\tqq number\twechat number\temail" << std::endl;
	contacts.print();
}

void manager::output_one(contractor* p) {
	if (p == nullptr) std::cout << "no such contractor" << std::endl;
	else std::cout << *p << std::endl;
}
