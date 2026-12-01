#include "contact_list.h"
#include <cctype>
#include <cstring>

// 常见姓氏的拼音首字母表：letters 和 surname_table 一一对应（拼音没有 I、U、V 开头的姓）。
// 一个汉字在 UTF-8 里占 3 个字节，所以表里每个汉字也是 3 个字节，查表时按 3 字节比较。
static const char letters[] = "ABCDEFGHJKLMNOPQRSTWXYZ";
static const char* const surname_table[] = {
	"安艾敖",																// A
	"白包鲍毕卞薄柏贝班",													// B
	"陈程崔蔡曹常柴昌车池储楚褚",											// C
	"邓丁董杜戴刁段狄窦东都党",												// D
	"鄂",																	// E
	"冯范方樊傅付符房封凤费",												// F
	"高郭顾龚葛耿关管谷桂甘宫古国盖",										// G
	"黄何韩胡贺侯洪郝华花霍惠杭",											// H
	"江蒋姜金贾焦季纪吉井荆景靳简鞠",										// J
	"孔康柯寇匡阚蒯",														// K
	"李刘林梁罗吕卢陆廖龙雷黎赖蓝郎柳鲁骆娄凌冷蔺廉连路栗",					// L
	"马毛梅孟莫苗闵牧缪麻茅米明满蒙",										// M
	"倪聂宁牛农南那",														// N
	"欧",																	// O
	"潘彭庞裴皮平蒲濮浦朴逄",												// P
	"钱秦邱乔齐强屈权全祁戚瞿覃曲丘裘秋仇",									// Q
	"任阮荣冉饶茹戎芮融",													// R
	"孙沈宋苏石史邵施司上佘单时盛山舒束双帅宿索沙尚师",						// S
	"唐田谭陶汤童涂屠滕通邰钭",											// T
	"王吴魏汪韦文万温翁武伍危巫乌卫隗毋闻",									// W
	"徐许谢夏肖萧熊薛席项向邢辛幸荀胥咸宣奚西解",							// X
	"杨叶姚尹于余袁严阎颜易俞殷岳云应尤游晏燕宇乐员",						// Y
	"张赵周郑朱钟邹曾章詹湛翟庄祝卓左宗訾支祖诸查仲"						// Z
};

contact_list::contact_list() : head(nullptr), count(0)
{
}

contact_list::~contact_list()
{
	clear();
}

void contact_list::clear()
{
	node* p = head;
	while (p != nullptr)
	{
		node* next = p->next;		// 先记住下一个结点，再删当前结点
		delete p;
		p = next;
	}
	head = nullptr;
	count = 0;
}

// 求姓氏的拼音首字母，比如"张"返回 'Z'，用来排序
char contact_list::first_letter(const std::string& name)
{
	if (name.empty()) return '#';

	unsigned char c = static_cast<unsigned char>(name[0]);
	if (c < 0x80)									// 拼音/英文名，首字母就是它自己
		return static_cast<char>(std::toupper(c));
	if (c < 0xE0)									// 不是 UTF-8 汉字
		return '#';

	int n = sizeof(surname_table) / sizeof(surname_table[0]);
	for (int i = 0; i < n; ++i)
	{
		const char* p = surname_table[i];
		while (*p != '\0')
		{
			if (std::strncmp(p, name.c_str(), 3) == 0) return letters[i];
			p += 3;
		}
	}
	return '#';										// 表里没有的生僻姓
}

// 把 '#'（生僻姓）当成 '{' 来比，让它们排在 Z 后面
static char sort_key(char c)
{
	return (c == '#') ? '{' : c;
}

// 排序规则：先比姓氏首字母，首字母相同再比姓名
bool contact_list::before(const contractor& a, const contractor& b)
{
	char la = sort_key(first_letter(a.getname()));
	char lb = sort_key(first_letter(b.getname()));
	if (la != lb) return la < lb;
	return a.getname() < b.getname();
}

// 插入：从头找第一个"应该排在它后面"的结点，插到它前面，链表始终有序
bool contact_list::add(const contractor& c)
{
	node* fresh = new node;
	fresh->data = c;
	fresh->next = nullptr;

	node* prev = nullptr;
	node* cur = head;
	while (cur != nullptr && before(cur->data, c))
	{
		prev = cur;
		cur = cur->next;
	}
	fresh->next = cur;
	if (prev == nullptr) head = fresh;				// 插在表头
	else prev->next = fresh;
	++count;
	return true;
}

contractor* contact_list::find(const std::string& name)
{
	for (node* p = head; p != nullptr; p = p->next)
	{
		if (p->data.getname() == name) return &p->data;
	}
	return nullptr;
}

bool contact_list::has_phone(const std::string& phone) const
{
	for (node* p = head; p != nullptr; p = p->next)
	{
		if (p->data.getphone() == phone) return true;
	}
	return false;
}

bool contact_list::drop(const std::string& name)
{
	node* prev = nullptr;
	node* cur = head;
	while (cur != nullptr && cur->data.getname() != name)
	{
		prev = cur;
		cur = cur->next;
	}
	if (cur == nullptr) return false;				// 没找到

	if (prev == nullptr) head = cur->next;			// 删的是第一个结点
	else prev->next = cur->next;
	delete cur;
	--count;
	return true;
}

// 重新排序：把结点一个个摘下来，按顺序重新接回去（插入排序）
// 修改姓名以后调用，因为姓名变了，结点在链表里的位置也应该跟着变
void contact_list::sort()
{
	node* ordered = nullptr;
	node* p = head;
	while (p != nullptr)
	{
		node* next = p->next;

		node* prev = nullptr;
		node* cur = ordered;
		while (cur != nullptr && before(cur->data, p->data))
		{
			prev = cur;
			cur = cur->next;
		}
		p->next = cur;
		if (prev == nullptr) ordered = p;
		else prev->next = p;

		p = next;
	}
	head = ordered;
}

void contact_list::print() const
{
	for (node* p = head; p != nullptr; p = p->next)
	{
		std::cout << p->data << std::endl;
	}
}
