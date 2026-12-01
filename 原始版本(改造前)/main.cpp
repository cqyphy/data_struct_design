#include "manager.h"

int main() {
	manager m;
	bool menu_cyc = true;
	while (menu_cyc)
	{
		main_menu();
		int tmp;
		std::cin >> tmp;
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
			std::cout << "input the name of the contractor that you want to delete:" << std::endl;
			std::string name;
			std::cin >> name;
			m.seek(name);
			break;
		}
		case 4:
		{
			std::cout << "input the name of the contractor that you want to delete:" << std::endl;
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
			std::cout << "input the name of the contractor that you want to delete:" << std::endl;
			std::string name;
			std::cin >> name;
			m.output_one(m.seek(name));
			break;
		}
		default:
			menu_cyc = false;
			break;
		}
	}
	
}