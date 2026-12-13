// ============================================================
// 第 034 集【必备】链表高频题目和必备技巧  ·  Code02_ReverseNodesInkGroup
// 题目：K 个一组翻转链表
//   每 k 个节点一组原地逆序，不足 k 个的尾巴保持原样。
// 题目链接：https://leetcode.cn/problems/reverse-nodes-in-k-group/
// 原文件  ：src/class034/Code02_ReverseNodesInkGroup.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_ReverseNodesInkGroup.cpp -o Code02
// 说明    ：LeetCode 模式（函数题）。提交时把 struct Code02_ReverseNodesInkGroup
//           改名 Solution，ListNode 用题面自带的、不要提交。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_ReverseNodesInkGroup {

    // 不要提交这个类
    struct ListNode {
        int val;
        ListNode* next;
        ListNode(int v = 0, ListNode* n = nullptr) : val(v), next(n) {}
    };

    // 提交如下的方法
    static ListNode* reverseKGroup(ListNode* head, int k) {
        ListNode* start = head;
        ListNode* end = teamEnd(start, k);
        if (end == nullptr) {
            return head;
        }
        // 第一组很特殊因为牵扯到换头的问题
        head = end;
        reverse(start, end);
        // 翻转之后start变成了上一组的结尾节点
        ListNode* lastTeamEnd = start;
        while (lastTeamEnd->next != nullptr) {
            start = lastTeamEnd->next;
            end = teamEnd(start, k);
            if (end == nullptr) {
                return head;
            }
            reverse(start, end);
            lastTeamEnd->next = end;
            lastTeamEnd = start;
        }
        return head;
    }

    // 当前组的开始节点是s，往下数k个找到当前组的结束节点返回
    static ListNode* teamEnd(ListNode* s, int k) {
        while (--k != 0 && s != nullptr) {
            s = s->next;
        }
        return s;
    }

    // s -> a -> b -> c -> e -> 下一组的开始节点
    // 上面的链表通过如下的reverse方法调整成 : e -> c -> b -> a -> s -> 下一组的开始节点
    static void reverse(ListNode* s, ListNode* e) {
        e = e->next;
        ListNode* pre = nullptr;
        ListNode* cur = s;
        ListNode* next = nullptr;
        while (cur != e) {
            next = cur->next;
            cur->next = pre;
            pre = cur;
            cur = next;
        }
        s->next = e;
    }
};

#ifndef NO_MAIN
int main() {
    using ListNode = Code02_ReverseNodesInkGroup::ListNode;
    // 1 -> 2 -> 3 -> 4 -> 5，k = 2
    ListNode* head = nullptr;
    for (int i = 5; i >= 1; i--) {
        head = new ListNode(i, head);
    }
    ListNode* cur = Code02_ReverseNodesInkGroup::reverseKGroup(head, 2);
    while (cur != nullptr) {
        cout << cur->val << (cur->next != nullptr ? " -> " : "\n");
        cur = cur->next;
    }
    // 2 -> 1 -> 4 -> 3 -> 5
    return 0;
}
#endif