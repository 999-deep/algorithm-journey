// ============================================================
// 第 034 集【必备】链表高频题目和必备技巧  ·  Code05_LinkedListCycleII
// 题目：环形链表 II（返回入环的第一个节点）
//   链表可能有环，求第一个入环节点；无环返回 nullptr。
//   要求不用哈希表，O(1) 额外空间。
// 题目链接：https://leetcode.cn/problems/linked-list-cycle-ii/
// 原文件  ：src/class034/Code05_LinkedListCycleII.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_LinkedListCycleII.cpp -o Code05
// 说明    ：LeetCode 模式（函数题）。提交时把 struct Code05_LinkedListCycleII
//           改名 Solution，ListNode 用题面自带的、不要提交。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_LinkedListCycleII {

    // 不要提交这个类
    struct ListNode {
        int val;
        ListNode* next;
        ListNode(int v = 0, ListNode* n = nullptr) : val(v), next(n) {}
    };

    // 提交如下的方法
    static ListNode* detectCycle(ListNode* head) {
        if (head == nullptr || head->next == nullptr || head->next->next == nullptr) {
            return nullptr;
        }
        ListNode* slow = head->next;
        ListNode* fast = head->next->next;
        while (slow != fast) {
            if (fast->next == nullptr || fast->next->next == nullptr) {
                return nullptr;
            }
            slow = slow->next;
            fast = fast->next->next;
        }
        fast = head;
        while (slow != fast) {
            slow = slow->next;
            fast = fast->next;
        }
        return slow;
    }
};

#ifndef NO_MAIN
int main() {
    using ListNode = Code05_LinkedListCycleII::ListNode;
    // 3 -> 2 -> 0 -> -4，尾巴 -4 指回 2（第二个节点）
    ListNode* n1 = new ListNode(3);
    ListNode* n2 = new ListNode(2);
    ListNode* n3 = new ListNode(0);
    ListNode* n4 = new ListNode(-4);
    n1->next = n2;
    n2->next = n3;
    n3->next = n4;
    n4->next = n2;

    ListNode* ans = Code05_LinkedListCycleII::detectCycle(n1);
    cout << (ans != nullptr ? ans->val : 0) << '\n';   // 2
    return 0;
}
#endif