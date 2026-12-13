// ============================================================
// 第 009 集【入门】单双链表及其反转-堆栈诠释  ·  ListReverse
// 题目：单双链表及其反转（堆栈视角）；顺带演示按值传递 / 按引用传递
//   1. 基本类型、String 按值传递；对象、数组的引用按值传递（改不了引用本身，能改指向的内容）
//   2. 单链表反转、双链表反转的指针重连过程
// 题目链接：https://leetcode.cn/problems/reverse-linked-list/
// 原文件  ：src/class009/ListReverse.java
// 编译    ：g++ -std=c++17 -O2 -Wall ListReverse.cpp -o ListReverse
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名（Java 的 ListReverse 里嵌套了 Number / ListNode /
// DoubleListNode / Solution，这里同样嵌套，保证调用路径一致）
struct ListReverse {

    // 按值传递：形参是副本，函数里改不动外面的 a
    static void f(int a) {
        a = 0;
    }

    // 自定义类：Java 里叫 Number，这里同名嵌套
    struct Number {
        int val;

        Number(int v) {
            val = v;
        }
    };

    // 形参 b 本身是副本（引用按值传递），把副本置空不影响外面的 b
    static void g1(Number* b) {
        b = nullptr;
    }

    // 但副本指向的还是同一个对象，改对象内部字段是生效的
    static void g2(Number* b) {
        b->val = 6;
    }

    // 数组同理：把副本置空不影响外面的数组
    static void g3(int* c) {
        c = nullptr;
    }

    // 通过副本改数组元素，改的是同一块内存
    static void g4(int* c) {
        c[0] = 100;
    }

    // 单链表节点
    struct ListNode {
        int val;
        ListNode* next;

        ListNode(int val) : val(val), next(nullptr) {}

        ListNode(int val, ListNode* next) : val(val), next(next) {}
    };

    // 反转单链表测试链接 : https://leetcode.cn/problems/reverse-linked-list/
    // 提交 LeetCode 时把下面的 reverseList 放到全局 ListNode 之后，
    // 类名改成 Solution（LeetCode 只认 Solution::reverseList）
    struct Solution {

        static ListNode* reverseList(ListNode* head) {
            ListNode* pre = nullptr;
            ListNode* next = nullptr;
            while (head != nullptr) {
                next = head->next;
                head->next = pre;
                pre = head;
                head = next;
            }
            return pre;
        }

    };

    // 双链表节点
    struct DoubleListNode {
        int value;
        DoubleListNode* last;
        DoubleListNode* next;

        DoubleListNode(int v) : value(v), last(nullptr), next(nullptr) {}
    };

    // 反转双链表
    // 没有找到测试链接
    // 如下方法是对的
    static DoubleListNode* reverseDoubleList(DoubleListNode* head) {
        DoubleListNode* pre = nullptr;
        DoubleListNode* next = nullptr;
        while (head != nullptr) {
            next = head->next;
            head->next = pre;
            head->last = next;
            pre = head;
            head = next;
        }
        return pre;
    }

};

#ifndef NO_MAIN
int main() {
    // int、long、byte、short
    // char、float、double、boolean
    // 还有String
    // 都是按值传递
    int a = 10;
    ListReverse::f(a);
    cout << a << '\n';

    // 其他类型按引用传递
    // 比如下面的Number是自定义的类
    ListReverse::Number* b = new ListReverse::Number(5);
    ListReverse::g1(b);
    cout << b->val << '\n';
    ListReverse::g2(b);
    cout << b->val << '\n';

    // 比如下面的一维数组
    int c[4] = {1, 2, 3, 4};
    ListReverse::g3(c);
    cout << c[0] << '\n';
    ListReverse::g4(c);
    cout << c[0] << '\n';

    delete b;
    return 0;
}
#endif