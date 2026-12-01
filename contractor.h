#pragma once
#include <iostream>

// ============================================================================
//  contractor —— 一条"通讯者"记录（姓名 / 电话 / QQ / 微信 / Email）
//
//  写法说明（作业要求：C with class，不用 STL 容器）：
//    * 成员用定长 char 数组保存字符串，不用 std::string；
//    * 成员全部 private，通过 get/set 访问，体现"封装"；
//    * 只保留一个友元 operator<< 方便输出，不做过多的运算符重载；
//    * 本类只负责"存一条数据 + 简单的取值/赋值"，不负责链表、不负责界面，
//      这样职责单一，老师问"这个类干什么用"时很好回答。
// ============================================================================
class contractor
{
public:
    // 各字段的最大长度（含结尾的 '\0'），用枚举而不是宏，便于在类的内部使用
    enum {
        NAME_LEN   = 32,
        PHONE_LEN  = 16,
        QQ_LEN     = 16,
        WECHAT_LEN = 32,
        EMAIL_LEN  = 64
    };

    contractor();                                     // 全部字段置为空串
    contractor(const char* name, const char* phone, const char* qq,
               const char* wechat, const char* email);

    // ---------------- 读接口（const 成员函数：不修改对象） ----------------
    const char* getName()   const { return name;   }
    const char* getPhone()  const { return phone;  }
    const char* getQQ()     const { return qq;     }
    const char* getWechat() const { return wechat; }
    const char* getEmail()  const { return email;  }

    // ---------------- 写接口（返回 false 表示参数为空/非法） ----------------
    bool setName(const char* s);
    bool setPhone(const char* s);
    bool setQQ(const char* s);
    bool setWechat(const char* s);
    bool setEmail(const char* s);

    friend std::ostream& operator<<(std::ostream& out, const contractor& p);

private:
    char name[NAME_LEN];
    char phone[PHONE_LEN];
    char qq[QQ_LEN];
    char wechat[WECHAT_LEN];
    char email[EMAIL_LEN];
};
