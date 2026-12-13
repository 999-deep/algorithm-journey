// ============================================================
// 第 034 集【必备】链表高频题目和必备技巧  ·  Code06_SortList
// 题目：排序链表
//   把无序单链表排成升序，要求 O(n log n) 时间、O(1) 额外空间、稳定。
// 题目链接：https://leetcode.cn/problems/sort-list/
// 原文件  ：src/class034/Code06_SortList.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_SortList.cpp -o Code06
// 说明    ：LeetCode 模式（函数题）。提交时把 struct Code06_SortList
//           改名 Solution，ListNode 用题面自带的、不要提交。
//           注意 start / end 在 Java 里是类静态字段，C++ 里用 inline static。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_SortList {

    // 不要提交这个类
    struct ListNode {
        int val;
        ListNode* next;
        ListNode(int v = 0, ListNode* n = nullptr) : val(v), next(n) {}
    };

    // 提交如下的方法
    // 时间复杂度O(n*logn)，额外空间复杂度O(1)，有稳定性
    // 注意为了额外空间复杂度O(1)，所以不能使用递归
    // 因为mergeSort递归需要O(log n)的额外空间
    static ListNode* sortList(ListNode* head) {
        int n = 0;
        ListNode* cur = head;
        while (cur != nullptr) {
            n++;
            cur = cur->next;
        }
        // l1...r1 每组的左部分
        // l2...r2 每组的右部分
        // next 下一组的开头
        // lastTeamEnd 上一组的结尾
        ListNode* l1;
        ListNode* r1;
        ListNode* l2;
        ListNode* r2;
        ListNode* next;
        ListNode* lastTeamEnd;
        for (int step = 1; step < n; step <<= 1) {
            // 第一组很特殊，因为要决定整个链表的头，所以单独处理
            l1 = head;
            r1 = findEnd(l1, step);
            l2 = r1->next;
            r2 = findEnd(l2, step);
            next = r2->next;
            r1->next = nullptr;
            r2->next = nullptr;
            merge(l1, r1, l2, r2);
            head = start;
            lastTeamEnd = end;
            while (next != nullptr) {
                l1 = next;
                r1 = findEnd(l1, step);
                l2 = r1->next;
                if (l2 == nullptr) {
                    lastTeamEnd->next = l1;
                    break;
                }
                r2 = findEnd(l2, step);
                next = r2->next;
                r1->next = nullptr;
                r2->next = nullptr;
                merge(l1, r1, l2, r2);
                lastTeamEnd->next = start;
                lastTeamEnd = end;
            }
        }
        return head;
    }

    // 包括s在内，往下数k个节点返回
    // 如果不够，返回最后一个数到的非空节点
    static ListNode* findEnd(ListNode* s, int k) {
        while (s->next != nullptr && --k != 0) {
            s = s->next;
        }
        return s;
    }

    inline static ListNode* start = nullptr;

    inline static ListNode* end = nullptr;

    // l1...r1 -> null : 有序的左部分
    // l2...r2 -> null : 有序的右部分
    // 整体merge在一起，保证有序
    // 并且把全局变量start设置为整体的头，全局变量end设置为整体的尾
    static void merge(ListNode* l1, ListNode* r1, ListNode* l2, ListNode* r2) {
        ListNode* pre;
        if (l1->val <= l2->val) {
            start = l1;
            pre = l1;
            l1 = l1->next;
        } else {
            start = l2;
            pre = l2;
            l2 = l2->next;
        }
        while (l1 != nullptr && l2 != nullptr) {
            if (l1->val <= l2->val) {
                pre->next = l1;
                pre = l1;
                l1 = l1->next;
            } else {
                pre->next = l2;
                pre = l2;
                l2 = l2->next;
            }
        }
        if (l1 != nullptr) {
            pre->next = l1;
            end = r1;
        } else {
            pre->next = l2;
            end = r2;
        }
    }
};

#ifndef NO_MAIN
int main() {
    using ListNode = Code06_SortList::ListNode;
    // 4 -> 2 -> 1 -> 3
    ListNode* head = nullptr;
    int a[] = {4, 2, 1, 3};
    for (int i = 3; i >= 0; i--) {
        head = new ListNode(a[i], head);
    }
    ListNode* cur = Code06_SortList::sortList(head);
    while (cur != nullptr) {
        cout << cur->val << (cur->next != nullptr ? " -> " : "\n");
        cur = cur->next;
    }
    // 1 -> 2 -> 3 -> 4
    return 0;
}
#endif