#pragma once
#include "contractor.h"

// ============================================================================
//  manager —— 通讯录管理器：自己维护一条"单向链表"，组织全部通讯者
//
//  数据结构（手写，不用 std::vector / std::list）：
//
//        head -> [姓名|电话|...|next] -> [ ... ] -> [ ... ] -> NULL
//
//    * 每个结点在需要时 new 出来，删除时 delete，容量不限；
//    * 链表中始终按"姓氏拼音首字母 + 姓名"升序排列（建立、插入、修改后都保持）；
//    * 用 head 记录表头，count 记录个数（避免每次数一遍链表）。
//
//  为什么不用数组/vector：
//    * 插入、删除不需要像顺序表那样搬动后面所有元素；
//    * 有序插入时可以顺着指针找到位置；
//    * vector 扩容时要整块搬移、还要 STL 容器——而作业明确要求手写链表。
// ============================================================================
class manager
{
public:
    manager();
    ~manager();

    // 链表自己持有 new 出来的内存，一旦"浅拷贝"就会有两个对象 delete 同一片内存，
    // 所以干脆禁止拷贝构造和赋值。（老师很可能问这一点）
    manager(const manager&) = delete;
    manager& operator=(const manager&) = delete;

    // ---------------- 作业要求的 7 个功能 ----------------
    bool loadFromFile(const char* filename);        // (1) 建立通讯录（读文件 + 排序）
    bool insertContact();                           // (2) 插入（含查重）
    bool searchByName(const char* name) const;      // (3) 按姓名查询
    bool modifyContact(const char* name);           // (4) 修改
    bool deleteContact(const char* name);           // (5) 删除
    void printAll() const;                          // (6) 输出全部
    bool saveToFile(const char* filename) const;    // 附加：保存到文件
    void printOne(const char* name) const;          // 附加：输出单条（查询时用）

    int  size() const { return count; }             // 记录条数
    void clear();                                   // 清空链表并释放内存

private:
    // ---- 结点：数据域 + 指针域。这是整个作业的核心数据结构 ----
    struct node {
        contractor data;      // 数据域：一条通讯者信息
        node*      next;      // 指针域：指向下一个结点
    };

    node* head;               // 表头指针，空表时为 nullptr
    int   count;              // 结点个数

    // ---------------- 内部工具函数 ----------------
    node* findByName(const char* name) const;                      // 查找，返回结点指针
    bool  nameExists(const char* name, const node* skip) const;    // 姓名是否重复
    bool  phoneExists(const char* phone, const node* skip) const;  // 电话是否重复
    void  appendTail(const contractor& c);                         // 尾插（建表用）
    void  insertSorted(const contractor& c);                       // 有序插入
    void  replaceNode(node* target, const contractor& c);          // 替换并重新排序
    void  removeNode(node* target);                                // 摘链 + delete

    node* mergeSort(node* h);                                      // 链表归并排序
    node* merge(node* a, node* b);                                 // 归并两段有序链表
    void  sortList() { head = mergeSort(head); }                   // 对整表排序

    static char initialOf(const char* name);                       // 姓氏拼音首字母
    static int  compareKey(const contractor& a, const contractor& b); // 比较排序关键字

    // ==================== 留给你自己写的扩展（见说明文档第五节） ====================
    //  1) 模糊查询：      void searchFuzzy(const char* keyword) const;
    //     做法：遍历链表，用 std::strstr(p->data.getName(), keyword) 判断"包含"，
    //           命中就打印，最后报告命中几条。
    //  2) 按手机号查询：  bool searchByPhone(const char* phone) const;
    //     做法：和 findByName 一样，只是 strcmp 的对象换成 p->data.getPhone()。
    //  3) 想优化建表速度：增加 node* tail 尾指针，把 appendTail 变成 O(1)
    //     （记得在构造函数、clear()、removeNode() 里同步维护 tail）。
    // ================================================================================
};
