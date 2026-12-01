#include "manager.h"
#include "input.h"

#include <cstring>
#include <cctype>
#include <fstream>
#include <iostream>

// ============================================================================
//  本文件 = 数据结构的实现（链表） + 各功能函数
//  说明：不出现任何 STL 容器（没有 vector / list / string），
//        链表结点的申请、连接、排序、释放全部自己写。
// ============================================================================

enum { FIELD_MAX = 64 };   // 从文件读入时，每个字段最多保存的字符数

// ---------------------------------------------------------------------------
//  几个界面/校验用的小工具（static 表示只在当前文件内可见）
// ---------------------------------------------------------------------------
static const char* show(const char* s)          // 空字段显示为 "-"，表格好看
{
    return (s != nullptr && s[0] != '\0') ? s : "-";
}

static void printHeader()
{
    std::cout << "序号\t姓名\t电话\tQQ\t微信\tEmail\n";
}

static void printDetail(const contractor& c)    // 单条记录的"明细"形式
{
    std::cout << "  姓名：" << show(c.getName()) << '\n'
              << "  电话：" << show(c.getPhone()) << '\n'
              << "  QQ  ：" << show(c.getQQ()) << '\n'
              << "  微信：" << show(c.getWechat()) << '\n'
              << "  Email：" << show(c.getEmail()) << '\n';
}

static bool isDigits(const char* s, int minLen, int maxLen)   // 是否全为数字且长度合适
{
    int n = 0;
    for (const char* p = s; p != nullptr && *p != '\0'; ++p, ++n) {
        if (!std::isdigit(static_cast<unsigned char>(*p))) return false;
    }
    return n >= minLen && n <= maxLen;
}

static bool hasAtAndDot(const char* s)          // 极简邮箱格式检查：有 '@'，后面还有 '.'
{
    const char* at = std::strchr(s, '@');
    if (at == nullptr || at == s) return false;
    const char* dot = std::strrchr(at, '.');
    return dot != nullptr && dot > at + 1 && dot[1] != '\0';
}

static void trim(char* s)                       // 去掉首尾空白
{
    if (s == nullptr) return;
    int len = static_cast<int>(std::strlen(s));
    while (len > 0 && (s[len - 1] == ' ' || s[len - 1] == '\t' || s[len - 1] == '\r')) {
        s[--len] = '\0';
    }
    int start = 0;
    while (s[start] == ' ' || s[start] == '\t') ++start;
    if (start > 0) {
        int i = 0;
        while (s[start + i] != '\0') { s[i] = s[start + i]; ++i; }
        s[i] = '\0';
    }
}

// 把 "姓名|电话|QQ|微信|Email" 一行拆成 5 个字段（少写的字段留空）
// 返回 false 表示这一行连姓名或电话都没有，是非法的数据行
static bool splitLine(char* line, char field[5][FIELD_MAX])
{
    for (int k = 0; k < 5; ++k) field[k][0] = '\0';

    char* p = line;
    for (int k = 0; k < 5 && p != nullptr; ++k) {
        char* bar = std::strchr(p, '|');        // 找下一个分隔符
        if (bar != nullptr) *bar = '\0';        // 就地断开
        int i = 0;
        while (p[i] != '\0' && i < FIELD_MAX - 1) { field[k][i] = p[i]; ++i; }
        field[k][i] = '\0';
        trim(field[k]);
        p = (bar != nullptr) ? bar + 1 : nullptr;
    }
    return field[0][0] != '\0' && field[1][0] != '\0';
}

// ============================================================================
//  姓氏 -> 拼音首字母 对照表
//
//  为什么需要它：要求"按姓氏的第一个字母排序"，而汉字没有"第一个字母"，
//  得先求拼音首字母。这里用一张常见姓氏表查表实现（"赵" -> 'Z'）。
//  * 汉字在 UTF-8 里占 3 个字节，所以表里每个汉字都是 3 字节，逐个 3 字节比较；
//  * 表里的空格只是给人看的分隔符，查表时会跳过；
//  * 表没收录的姓氏返回 '#'，统一排在最后（不影响程序正确性）。
//  想升级成"GB2312 编码区间法"（不用表也能求出所有汉字的首字母），
//  见《改造说明与答辩要点.md》第五节的思路（5-1）。
// ============================================================================
struct initialGroup {
    char        letter;     // 拼音首字母
    const char* surnames;   // 以该字母开头的常见姓氏
};

static const initialGroup kSurnameTable[] = {
    { 'A', "安 艾 敖" },
    { 'B', "白 包 鲍 毕 卞 步 薄 柏 边 卜 别 贝 班 暴" },
    { 'C', "陈 程 崔 蔡 曹 常 柴 昌 车 池 储 楚 褚 丛 迟 巢 苍 岑 谌" },
    { 'D', "邓 丁 董 杜 戴 刁 段 狄 窦 东 都 党 堵 端 独" },
    { 'E', "鄂" },
    { 'F', "冯 范 方 樊 傅 付 符 房 封 凤 费 丰 伏" },
    { 'G', "高 郭 顾 龚 葛 耿 关 管 谷 桂 巩 甘 宫 勾 古 弓 国 郜 盖" },
    { 'H', "黄 何 韩 胡 贺 侯 洪 郝 华 花 霍 惠 杭 弘 桓 后" },
    { 'J', "江 蒋 姜 金 贾 焦 季 纪 吉 井 荆 景 靳 简 鞠 居 冀" },
    { 'K', "孔 康 柯 寇 匡 阚 蒯" },
    { 'L', "李 刘 林 梁 罗 吕 卢 陆 廖 龙 雷 黎 赖 蓝 郎 柳 鲁 骆 娄 栾 凌 冷 蔺 厉 廉 连 路 栗" },
    { 'M', "马 毛 梅 孟 莫 苗 闵 牧 缪 麻 茅 米 明 满 蒙 牟" },
    { 'N', "倪 聂 宁 牛 农 南 那" },
    { 'O', "欧" },
    { 'P', "潘 彭 庞 裴 皮 平 蒲 濮 浦 朴 逄 蓬" },
    { 'Q', "钱 秦 邱 乔 齐 强 屈 权 全 祁 戚 瞿 覃 曲 丘 裘 秋 仇" },
    { 'R', "任 阮 荣 冉 饶 茹 戎 芮 融" },
    { 'S', "孙 沈 宋 苏 石 史 邵 施 司 上 佘 单 时 盛 山 舒 束 双 帅 宿 索 沙 尚 师 眭 厍" },
    { 'T', "唐 田 谭 陶 汤 童 涂 屠 滕 通 邰 钭" },
    { 'W', "王 吴 魏 汪 韦 文 万 温 翁 武 伍 危 巫 乌 卫 隗 毋 闻 蔚" },
    { 'X', "徐 许 谢 夏 肖 萧 熊 薛 席 项 向 邢 辛 幸 荀 胥 咸 宣 奚 西 解" },
    { 'Y', "杨 叶 姚 尹 于 余 袁 严 阎 颜 易 俞 殷 岳 云 应 尤 游 晏 燕 宇 乐 员 羊 越" },
    { 'Z', "张 赵 周 郑 朱 钟 邹 曾 章 詹 湛 翟 庄 祝 卓 左 宗 訾 支 祖 诸 查 仲 昝" }
};

// 求姓氏的拼音首字母
char manager::initialOf(const char* name)
{
    if (name == nullptr || name[0] == '\0') return '#';

    unsigned char b0 = static_cast<unsigned char>(name[0]);
    if (b0 < 0x80) {                                   // 以英文字母/拼音开头，如 "Zhang San"
        if (std::isalpha(b0)) return static_cast<char>(std::toupper(b0));
        return '#';
    }
    if (b0 >= 0xE0 && b0 < 0xF0) {                     // UTF-8 汉字（3 字节）
        const unsigned count = sizeof(kSurnameTable) / sizeof(kSurnameTable[0]);
        for (unsigned i = 0; i < count; ++i) {
            const char* p = kSurnameTable[i].surnames;
            while (*p != '\0') {
                if (*p == ' ') { ++p; continue; }       // 跳过排版用的空格
                if (std::strncmp(p, name, 3) == 0) return kSurnameTable[i].letter;
                p += 3;                                 // 一个汉字 3 字节
            }
        }
    }
    return '#';                                         // 表里没有的姓氏
}

// 排序关键字比较：先比拼音首字母，再比姓名本身
// '#'（未知姓氏）映射成 '{'，这样它排在 'Z' 后面而不是前面
static char sortKey(char initial) { return (initial == '#') ? '{' : initial; }

int manager::compareKey(const contractor& a, const contractor& b)
{
    char ia = sortKey(initialOf(a.getName()));
    char ib = sortKey(initialOf(b.getName()));
    if (ia != ib) return (ia < ib) ? -1 : 1;

    int r = std::strcmp(a.getName(), b.getName());
    if (r != 0) return (r < 0) ? -1 : 1;
    return 0;
}

// ============================================================================
//  构造 / 析构 / 清空
// ============================================================================
manager::manager() : head(nullptr), count(0)
{
}

manager::~manager()
{
    clear();          // 不释放的话就是内存泄漏——老师一定会问这个
}

void manager::clear()
{
    node* p = head;
    while (p != nullptr) {
        node* nextNode = p->next;   // 先记住下一个，再删当前
        delete p;
        p = nextNode;
    }
    head = nullptr;
    count = 0;
}

// ============================================================================
//  查找类操作：从表头顺着 next 一路比较，O(n)
// ============================================================================
manager::node* manager::findByName(const char* name) const
{
    for (node* p = head; p != nullptr; p = p->next) {
        if (std::strcmp(p->data.getName(), name) == 0) return p;
    }
    return nullptr;      // 找不到返回空指针（原程序返回下标 -1，链表没有下标）
}

// skip 表示"跳过这个结点不算"，修改姓名时用它排除自己
bool manager::nameExists(const char* name, const node* skip) const
{
    for (const node* p = head; p != nullptr; p = p->next) {
        if (p == skip) continue;
        if (std::strcmp(p->data.getName(), name) == 0) return true;
    }
    return false;
}

bool manager::phoneExists(const char* phone, const node* skip) const
{
    for (const node* p = head; p != nullptr; p = p->next) {
        if (p == skip) continue;
        if (std::strcmp(p->data.getPhone(), phone) == 0) return true;
    }
    return false;
}

// ============================================================================
//  插入类操作
// ============================================================================
// 尾插：直接挂在最后一个结点后面，O(n)。建表（读文件）时用它，读完之后统一排序
void manager::appendTail(const contractor& c)
{
    node* fresh = new node;
    fresh->data = c;
    fresh->next = nullptr;

    if (head == nullptr) {
        head = fresh;
    }
    else {
        node* p = head;
        while (p->next != nullptr) p = p->next;
        p->next = fresh;
    }
    ++count;
}

// 有序插入：边找位置边比较，插完链表仍然有序（插入排序的思想），O(n)
// 具体做法：找到第一个"关键字比新结点大"的结点 cur，插到 cur 前面
void manager::insertSorted(const contractor& c)
{
    node* fresh = new node;
    fresh->data = c;
    fresh->next = nullptr;

    node* prev = nullptr;
    node* cur  = head;
    while (cur != nullptr && compareKey(cur->data, c) <= 0) {
        prev = cur;
        cur = cur->next;
    }
    fresh->next = cur;
    if (prev == nullptr) head = fresh;      // 插在表头
    else                 prev->next = fresh;
    ++count;
}

// 修改姓名后，结点在链表中的位置可能变了，所以要摘下来重新按序插入
void manager::replaceNode(node* target, const contractor& c)
{
    if (target == nullptr) return;
    removeNode(target);      // 先摘链 + delete（count - 1）
    insertSorted(c);         // 再按新关键字插回去（count + 1）
}

// ============================================================================
//  删除：摘链 + delete
// ============================================================================
void manager::removeNode(node* target)
{
    if (target == nullptr) return;
    if (head == target) {
        head = target->next;
    }
    else {
        node* prev = head;
        while (prev != nullptr && prev->next != target) prev = prev->next;
        if (prev == nullptr) return;        // 不在链表里（正常不会发生）
        prev->next = target->next;
    }
    delete target;
    --count;
}

// ============================================================================
//  排序：链表归并排序（O(n log n)），只用指针重接，不需要额外数组
//  （vector 版本可以用 std::sort，这里不许用 STL，就手写归并）
// ============================================================================
manager::node* manager::merge(node* a, node* b)
{
    node dummy;                 // 哑结点：省掉"第一个结点要特殊处理"的麻烦
    dummy.next = nullptr;
    node* tail = &dummy;

    while (a != nullptr && b != nullptr) {
        if (compareKey(a->data, b->data) <= 0) { tail->next = a; a = a->next; }
        else                                   { tail->next = b; b = b->next; }
        tail = tail->next;
    }
    tail->next = (a != nullptr) ? a : b;    // 接上剩下的那一段
    return dummy.next;
}

manager::node* manager::mergeSort(node* h)
{
    if (h == nullptr || h->next == nullptr) return h;   // 0 或 1 个结点，天然有序

    // 快慢指针找中点，把链表切成两半
    node* slow = h;
    node* fast = h->next;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }
    node* second = slow->next;
    slow->next = nullptr;

    node* left  = mergeSort(h);
    node* right = mergeSort(second);
    return merge(left, right);
}

// ============================================================================
//  功能 (1)：建立通讯录
//  文件格式：每行一条，字段用 '|' 分隔，例如
//      张三|13800138000|123456789|zhangsan_wx|zhangsan@example.com
//  空行和以 '#' 开头的行会被忽略；姓名或电话为空的行视为非法行。
// ============================================================================
bool manager::loadFromFile(const char* filename)
{
    std::ifstream in(filename, std::ios::in | std::ios::binary);
    if (!in.is_open()) {
        std::cout << "打开文件失败：" << filename << "\n"
                  << "（请确认文件名、路径，或把数据文件放在程序的工作目录下）\n";
        return false;
    }

    if (count > 0) {
        std::cout << "当前通讯录已有 " << count << " 条记录，载入前是否先清空？(y/n)：";
        bool yes = false;
        if (!readConfirm(yes)) { std::cout << '\n'; return false; }
        if (yes) {
            clear();
        }
        else {
            std::cout << "保留原有记录，文件中的记录将追加进来。\n";
        }
    }

    char line[512];
    int lineNo = 0, added = 0, dup = 0, bad = 0;

    while (in.getline(line, sizeof(line))) {
        ++lineNo;

        // 去掉行尾的 '\r'（文本文件用 Windows 换行时每行末尾会有它）
        int len = static_cast<int>(std::strlen(line));
        while (len > 0 && (line[len - 1] == '\r' || line[len - 1] == ' ' || line[len - 1] == '\t')) {
            line[--len] = '\0';
        }

        char* text = line;
        if (lineNo == 1) {                       // 去掉文件开头的 UTF-8 BOM
            unsigned char* u = reinterpret_cast<unsigned char*>(text);
            if (u[0] == 0xEF && u[1] == 0xBB && u[2] == 0xBF) text += 3;
        }
        if (text[0] == '\0' || text[0] == '#') continue;   // 空行、注释行

        char field[5][FIELD_MAX];
        if (!splitLine(text, field)) {
            std::cout << "第 " << lineNo << " 行格式不对（缺少姓名或电话），已跳过。\n";
            ++bad;
            continue;
        }
        contractor c(field[0], field[1], field[2], field[3], field[4]);

        if (nameExists(c.getName(), nullptr)) {  // 建表时也查重
            std::cout << "第 " << lineNo << " 行：姓名 " << c.getName() << " 重复，已跳过。\n";
            ++dup;
            continue;
        }
        appendTail(c);
        ++added;
    }

    sortList();      // 全部读入后统一归并排序：按姓氏拼音首字母 A~Z

    std::cout << "载入完成：新增 " << added << " 条";
    if (dup > 0) std::cout << "，姓名重复跳过 " << dup << " 条";
    if (bad > 0) std::cout << "，格式错误跳过 " << bad << " 条";
    std::cout << "，当前共 " << count << " 条记录。\n";
    return true;
}

// ============================================================================
//  功能 (2)：插入 + 查重
//  查重做了两道：姓名重复、电话重复（姓名重复直接拒绝，电话重复也拒绝）
// ============================================================================
bool manager::insertContact()
{
    char name[contractor::NAME_LEN];
    char phone[contractor::PHONE_LEN];
    char qq[contractor::QQ_LEN];
    char wechat[contractor::WECHAT_LEN];
    char email[contractor::EMAIL_LEN];

    std::cout << "请输入姓名：";
    if (!readLine(name, sizeof(name))) return false;
    if (name[0] == '\0') {
        std::cout << "姓名不能为空，插入取消。\n";
        return false;
    }
    if (nameExists(name, nullptr)) {                 // 查重 1：姓名
        std::cout << "已存在同名通讯者，插入取消。已有记录为：\n";
        printDetail(findByName(name)->data);
        return false;
    }

    std::cout << "请输入电话：";
    if (!readLine(phone, sizeof(phone))) return false;
    if (!isDigits(phone, 7, 15)) {
        std::cout << "电话必须是 7~15 位数字（手机 11 位），插入取消。\n";
        return false;
    }
    if (phoneExists(phone, nullptr)) {               // 查重 2：电话
        std::cout << "这个电话号码已被其他通讯者使用，插入取消。\n";
        return false;
    }

    std::cout << "请输入 QQ 号（可留空）：";
    if (!readLine(qq, sizeof(qq))) return false;
    if (qq[0] != '\0' && !isDigits(qq, 5, 12)) {
        std::cout << "QQ 号应为 5~12 位数字，插入取消。\n";
        return false;
    }

    std::cout << "请输入微信号（可留空）：";
    if (!readLine(wechat, sizeof(wechat))) return false;

    std::cout << "请输入 Email（可留空）：";
    if (!readLine(email, sizeof(email))) return false;
    if (email[0] != '\0' && !hasAtAndDot(email)) {
        std::cout << "Email 格式不正确（应包含 @ 和 .），插入取消。\n";
        return false;
    }

    insertSorted(contractor(name, phone, qq, wechat, email));
    std::cout << "插入成功，当前共 " << count << " 条记录。\n";
    return true;
}

// ============================================================================
//  功能 (3)：按姓名查询
//  注意：链表里没有"下标"这个概念，所以原来 seek() 返回 int 下标的写法
//        必须改成返回结点指针 node*，详见改造说明文档。
// ============================================================================
bool manager::searchByName(const char* name) const
{
    const node* target = findByName(name);
    if (target == nullptr) {
        std::cout << "没有找到姓名为 " << name << " 的通讯者。\n";
        return false;
    }

    // 顺便算出它是链表里的第几条（遍历一次，O(n)）
    int index = 0;
    for (const node* p = head; p != nullptr; p = p->next) {
        ++index;
        if (p == target) break;
    }
    std::cout << "找到记录（链表中第 " << index << " 个结点，首字母 ";
    char ini = initialOf(target->data.getName());
    std::cout << (ini == '#' ? '?' : ini) << "）：\n";
    printDetail(target->data);
    return true;
}

void manager::printOne(const char* name) const
{
    searchByName(name);
}

// ============================================================================
//  功能 (4)：修改
//  关键点：如果改了姓名，排序关键字变了，结点在链表中的位置也要变，
//          所以要把该结点摘下来、按新姓名重新有序插入（replaceNode）。
//          改其它字段不影响顺序，直接 set 即可。
// ============================================================================
bool manager::modifyContact(const char* name)
{
    node* p = findByName(name);
    if (p == nullptr) {
        std::cout << "没有找到姓名为 " << name << " 的通讯者，无法修改。\n";
        return false;
    }

    std::cout << "要修改的记录：\n";
    printDetail(p->data);

    bool changed = false;
    while (true) {
        std::cout << "请选择要修改的项：\n"
                  << "  1.姓名   2.电话   3.QQ   4.微信   5.Email   0.完成返回\n"
                  << "选择：";
        int choice = -1;
        if (!readInt(choice)) {
            if (std::cin.eof()) { std::cout << '\n'; return changed; }
            std::cout << "无效输入，请输入 0~5 的数字。\n";
            continue;
        }

        if (choice == 0) break;

        char buf[contractor::EMAIL_LEN];      // 取最长字段的容量，够所有字段用
        if (choice == 1) {
            std::cout << "输入新姓名：";
            if (!readLine(buf, contractor::NAME_LEN)) return changed;
            if (buf[0] == '\0') {
                std::cout << "姓名不能为空。\n";
                continue;
            }
            if (std::strcmp(buf, p->data.getName()) == 0) {
                std::cout << "新姓名与原姓名相同，无需修改。\n";
                continue;
            }
            if (nameExists(buf, p)) {          // 排除自己以后再查重
                std::cout << "该姓名已被其他通讯者使用，修改取消。\n";
                continue;
            }
            contractor tmp = p->data;          // 先复制一份数据（p 马上要被 delete）
            tmp.setName(buf);
            replaceNode(p, tmp);               // 摘链、重插，链表重新有序
            p = findByName(buf);               // 旧指针已失效，重新定位
            std::cout << "姓名已修改，链表已按新姓氏重新排序。\n";
            changed = true;
        }
        else if (choice == 2) {
            std::cout << "输入新电话：";
            if (!readLine(buf, contractor::PHONE_LEN)) return changed;
            if (!isDigits(buf, 7, 15)) {
                std::cout << "电话必须是 7~15 位数字。\n";
                continue;
            }
            if (phoneExists(buf, p)) {
                std::cout << "该电话已被其他通讯者使用。\n";
                continue;
            }
            p->data.setPhone(buf);
            changed = true;
        }
        else if (choice == 3) {
            std::cout << "输入新 QQ（留空表示清除）：";
            if (!readLine(buf, contractor::QQ_LEN)) return changed;
            if (buf[0] != '\0' && !isDigits(buf, 5, 12)) {
                std::cout << "QQ 号应为 5~12 位数字。\n";
                continue;
            }
            p->data.setQQ(buf);
            changed = true;
        }
        else if (choice == 4) {
            std::cout << "输入新微信号（留空表示清除）：";
            if (!readLine(buf, contractor::WECHAT_LEN)) return changed;
            p->data.setWechat(buf);
            changed = true;
        }
        else if (choice == 5) {
            std::cout << "输入新 Email（留空表示清除）：";
            if (!readLine(buf, contractor::EMAIL_LEN)) return changed;
            if (buf[0] != '\0' && !hasAtAndDot(buf)) {
                std::cout << "Email 格式不正确（应包含 @ 和 .）。\n";
                continue;
            }
            p->data.setEmail(buf);
            changed = true;
        }
        else {
            std::cout << "无效的选项，请输入 0~5。\n";
        }
    }

    if (changed) {
        std::cout << "修改后的记录：\n";
        printDetail(p->data);
    }
    else {
        std::cout << "没有做任何修改。\n";
    }
    return changed;
}

// ============================================================================
//  功能 (5)：删除（先显示记录，确认后再删）
// ============================================================================
bool manager::deleteContact(const char* name)
{
    node* p = findByName(name);
    if (p == nullptr) {
        std::cout << "没有找到姓名为 " << name << " 的通讯者，无法删除。\n";
        return false;
    }

    std::cout << "要删除的记录：\n";
    printDetail(p->data);
    std::cout << "确认删除？(y/n)：";
    bool yes = false;
    if (!readConfirm(yes)) { std::cout << '\n'; return false; }
    if (!yes) {
        std::cout << "已取消删除。\n";
        return false;
    }

    removeNode(p);                 // 摘链 + delete，内存不会泄漏
    std::cout << "删除成功，当前共 " << count << " 条记录。\n";
    return true;
}

// ============================================================================
//  功能 (6)：输出全部（按首字母分组显示，顺便证明链表确实是有序的）
// ============================================================================
void manager::printAll() const
{
    if (head == nullptr) {
        std::cout << "通讯录为空，暂无记录。\n";
        return;
    }

    std::cout << "共 " << count << " 条记录（按姓氏拼音首字母 A~Z 排列）：\n";
    printHeader();

    char lastGroup = '\0';
    int  index = 0;
    for (const node* p = head; p != nullptr; p = p->next) {
        ++index;
        char ini = sortKey(initialOf(p->data.getName()));
        if (ini != lastGroup) {                       // 换了一个首字母就打印分组线
            std::cout << "-------- [ " << (ini == '{' ? '#' : ini) << " ] --------\n";
            lastGroup = ini;
        }
        std::cout << index << '\t'
                  << show(p->data.getName()) << '\t'
                  << show(p->data.getPhone()) << '\t'
                  << show(p->data.getQQ()) << '\t'
                  << show(p->data.getWechat()) << '\t'
                  << show(p->data.getEmail()) << '\n';
    }
}

// ============================================================================
//  附加功能：保存到文件（格式与载入时一致，保存后下次可以直接载入）
// ============================================================================
bool manager::saveToFile(const char* filename) const
{
    std::ofstream out(filename, std::ios::out | std::ios::trunc);
    if (!out.is_open()) {
        std::cout << "无法写入文件：" << filename << '\n';
        return false;
    }
    for (const node* p = head; p != nullptr; p = p->next) {
        out << p->data.getName()   << '|'
            << p->data.getPhone()  << '|'
            << p->data.getQQ()     << '|'
            << p->data.getWechat() << '|'
            << p->data.getEmail()  << '\n';
    }
    std::cout << "已把 " << count << " 条记录保存到 " << filename
              << "（UTF-8 文本，字段用 '|' 分隔）\n";
    return true;
}
