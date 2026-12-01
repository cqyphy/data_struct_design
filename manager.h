#pragma once
#include "contractor.h"
#include <vector>
class manager
{
private:
	std::vector<contractor> contractors;
public:
	manager() = default;
	//功能模块
	void build_by_files(std::string filename);
	bool insert();
	int seek(std::string name);
	void alter_info(std::string name);
	bool drop();
	void output_all();
	void output_one(int where);
};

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