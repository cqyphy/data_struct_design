#include "manager.h"
#include <windows.h>		//SetConsoleOutputCP：让控制台按 UTF-8 显示中文姓名

int main() {
	SetConsoleOutputCP(65001);
	SetConsoleCP(65001);

	manager m;
	bool menu_cyc = true;
	while (menu_cyc)
	{
		main_menu();
		int tmp;
		if (!(std::cin >> tmp))			//输入了字母等非法内容时不让程序空转
		{
			if (std::cin.eof()) break;
			std::cin.clear();
			std::cin.ignore(1024, '\n');
			std::cout << "invalid input" << std::endl;
			continue;
		}
		std::cin.ignore(1024, '\n');	//吃掉本行剩下的回车，不然 insert 里的 getline 会读到空行
		switch (tmp)
		{
		case 1:
		{
			std::string filename;
			std::cout << "input file's name:" << std::endl;
			std::cin >> filename;
			m.build_by_files(filename);
			break;
		}
		case 2:
			m.insert();
			break;
		case 3:
		{
			std::cout << "input the name of the contractor that you want to seek:" << std::endl;
			std::string name;
			std::cin >> name;
			m.output_one(m.seek(name));		//原来只调用 seek 没有输出
			break;
		}
		case 4:
		{
			std::cout << "input the name of the contractor that you want to alter:" << std::endl;
			std::string name;
			std::cin >> name;
			m.alter_info(name);
			break;
		}
		case 5:
			m.drop();
			break;
		case 6:
			m.output_all();
			break;
		case 7:
		{
			std::cout << "input the name of the contractor that you want to output:" << std::endl;
			std::string name;
			std::cin >> name;
			m.output_one(m.seek(name));
			break;
		}
		case 8:
			menu_cyc = false;
			break;
		default:
			std::cout << "no such choice" << std::endl;
			break;
		}
	}
	return 0;
}
