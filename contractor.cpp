#include "contractor.h"
#include <cstring>

// ---------------------------------------------------------------------------
//  内部小工具：安全的字符串拷贝
//  作用：把 src 拷进 dst（容量 size），保证一定以 '\0' 结尾、一定不越界。
//  这里不用 strncpy（它不保证结尾 '\0'），手写最省事：
//  老师问"为什么"时回答 —— 定长数组 + 手写拷贝，长度可控，不会越界。
// ---------------------------------------------------------------------------
static void copyStr(char* dst, int size, const char* src)
{
    if (size <= 0) return;
    if (src == nullptr) { dst[0] = '\0'; return; }
    int i = 0;
    while (i < size - 1 && src[i] != '\0') {
        dst[i] = src[i];
        ++i;
    }
    dst[i] = '\0';
}

contractor::contractor()
{
    name[0]   = '\0';
    phone[0]  = '\0';
    qq[0]     = '\0';
    wechat[0] = '\0';
    email[0]  = '\0';
}

contractor::contractor(const char* name_, const char* phone_, const char* qq_,
                       const char* wechat_, const char* email_)
{
    copyStr(name,   NAME_LEN,   name_);
    copyStr(phone,  PHONE_LEN,  phone_);
    copyStr(qq,     QQ_LEN,     qq_);
    copyStr(wechat, WECHAT_LEN, wechat_);
    copyStr(email,  EMAIL_LEN,  email_);
}

// 下面 5 个 set 函数：姓名、电话不允许为空（返回 false 让上层提示），
// QQ / 微信 / Email 允许留空（通讯录里确实可能没填）
bool contractor::setName(const char* s)
{
    if (s == nullptr || s[0] == '\0') return false;
    copyStr(name, NAME_LEN, s);
    return true;
}

bool contractor::setPhone(const char* s)
{
    if (s == nullptr || s[0] == '\0') return false;
    copyStr(phone, PHONE_LEN, s);
    return true;
}

bool contractor::setQQ(const char* s)
{
    copyStr(qq, QQ_LEN, s == nullptr ? "" : s);
    return true;
}

bool contractor::setWechat(const char* s)
{
    copyStr(wechat, WECHAT_LEN, s == nullptr ? "" : s);
    return true;
}

bool contractor::setEmail(const char* s)
{
    copyStr(email, EMAIL_LEN, s == nullptr ? "" : s);
    return true;
}

// 输出格式：一条记录占一行，字段之间用 '\t' 分隔
// 参数用 const 引用：既能输出 const 对象，又避免整体拷贝
std::ostream& operator<<(std::ostream& out, const contractor& p)
{
    out << p.name << '\t' << p.phone << '\t' << p.qq << '\t' << p.wechat << '\t' << p.email;
    return out;
}
