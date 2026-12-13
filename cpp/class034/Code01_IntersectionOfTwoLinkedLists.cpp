// ============================================================
// 第 034 集【必备】链表高频题目和必备技巧  ·  Code01_IntersectionOfTwoLinkedLists
// 题目：相交链表
//   两条无环单链表可能在某个节点之后共用同一段尾巴，
//   返回它们相交的第一个节点；不相交返回 nullptr。
// 题目链接：https://leetcode.cn/problems/intersection-of-two-linked-lists/
// 原文件  ：src/class034/Code01_IntersectionOfTwoLinkedLists.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_IntersectionOfTwoLinkedLists.cpp -o Code01
// 说明    ：LeetCode 模式（函数题）。提交时把 struct Code01_IntersectionOfTwoLinkedLists
//           改名 Solution，ListNode 用题面自带的、不要提交。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_IntersectionOfTwoLinkedLists {

    // 提交时不要提交这个类
    struct ListNode {
        int val;
        ListNode* next;
        ListNode(int v = 0, ListNode* n = nullptr) : val(v), next(n) {}
    };

    // 提交如下的方法
    static ListNode* getIntersectionNode(ListNode* h1, ListNode* h2) {
        if (h1 == nullptr || h2 == nullptr) {
            return nullptr;
        }
        ListNode* a = h1;
        ListNode* b = h2;
        int diff = 0;
        // 两个人分别走到自己的尾巴，diff 就是两条链的长度差
        while (a->next != nullptr) {
            a = a->next;
            diff++;
        }
        while (b->next != nullptr) {
            b = b->next;
            diff--;
        }
        // 尾巴都不是同一个节点，说明根本不相交
        if (a != b) {
            return nullptr;
        }
        // 让 a 指向长的那条，b 指向短的那条
        if (diff >= 0) {
            a = h1;
            b = h2;
        } else {
            a = h2;
            b = h1;
        }
        // 长的先走 |diff| 步，两条就"对齐"了
        diff = abs(diff);
        while (diff-- != 0) {
            a = a->next;
        }
        // 对齐之后一起走，第一次相遇就是相交点
        while (a != b) {
            a = a->next;
            b = b->next;
        }
        return a;
    }
};

#ifndef NO_MAIN
int main() {
    using ListNode = Code01_IntersectionOfTwoLinkedLists::ListNode;
    // 公共尾巴 8 -> 9 -> 10
    ListNode* tail = new ListNode(10);
    tail = new ListNode(9, tail);
    tail = new ListNode(8, tail);
    // A: 1 -> 2 -> 8 -> 9 -> 10
    ListNode* h1 = new ListNode(2, tail);
    h1 = new ListNode(1, h1);
    // B: 3 -> 8 -> 9 -> 10
    ListNode* h2 = new ListNode(3, tail);

    ListNode* ans = Code01_IntersectionOfTwoLinkedLists::getIntersectionNode(h1, h2);
    cout << (ans != nullptr ? ans->val : -1) << '\n';   // 8
    return 0;
}
#endif