#include "contractor.h"

std::ostream& operator<< (std::ostream& out, const contractor& p) {
	out << p.name << '\t' << p.phone_num << '\t' << p.qq_num << '\t' << p.wechat_num << '\t' << p.email ;
	return out;
}
