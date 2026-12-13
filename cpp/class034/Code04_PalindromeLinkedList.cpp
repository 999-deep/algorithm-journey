// ============================================================
// 第 034 集【必备】链表高频题目和必备技巧  ·  Code04_PalindromeLinkedList
// 题目：回文链表
//   判断单链表是否左右对称，要求 O(1) 额外空间，并且判断完把链表还原。
// 题目链接：https://leetcode.cn/problems/palindrome-linked-list/
// 原文件  ：src/class034/Code04_PalindromeLinkedList.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_PalindromeLinkedList.cpp -o Code04
// 说明    ：LeetCode 模式（函数题）。提交时把 struct Code04_PalindromeLinkedList
//           改名 Solution，ListNode 用题面自带的、不要提交。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_PalindromeLinkedList {

    // 不要提交这个类
    struct ListNode {
        int val;
        ListNode* next;
        ListNode(int v = 0, ListNode* n = nullptr) : val(v), next(n) {}
    };

    // 提交如下的方法
    static bool isPalindrome(ListNode* head) {
        if (head == nullptr || head->next == nullptr) {
            return true;
        }
        ListNode* slow = head;
        ListNode* fast = head;
        // 找中点
        while (fast->next != nullptr && fast->next->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }
        // 现在中点就是slow，从中点开始往后的节点逆序
        ListNode* pre = slow;
        ListNode* cur = pre->next;
        ListNode* next = nullptr;
        pre->next = nullptr;
        while (cur != nullptr) {
            next = cur->next;
            cur->next = pre;
            pre = cur;
            cur = next;
        }
        // 上面的过程已经把链表调整成从左右两侧往中间指
        // head -> ... -> slow <- ... <- pre
        bool ans = true;
        ListNode* left = head;
        ListNode* right = pre;
        // left往右、right往左，每一步比对值是否一样，如果某一步不一样答案就是false
        while (left != nullptr && right != nullptr) {
            if (left->val != right->val) {
                ans = false;
                break;
            }
            left = left->next;
            right = right->next;
        }
        // 本着不坑的原则，把链表调整回原来的样子再返回判断结果
        cur = pre->next;
        pre->next = nullptr;
        next = nullptr;
        while (cur != nullptr) {
            next = cur->next;
            cur->next = pre;
            pre = cur;
            cur = next;
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    using ListNode = Code04_PalindromeLinkedList::ListNode;
    // 1 -> 2 -> 2 -> 1
    ListNode* head = nullptr;
    int a[] = {1, 2, 2, 1};
    for (int i = 3; i >= 0; i--) {
        head = new ListNode(a[i], head);
    }
    cout << (Code04_PalindromeLinkedList::isPalindrome(head) ? "true" : "false") << '\n';
    return 0;
}
#endif