// ============================================================
// 第 010 集【入门】链表入门题目-合并两个有序链表  ·  MergeTwoLists
// 题目：合并两个有序链表
//   将两个升序链表合并为一个新的升序链表并返回，
//   新链表是通过拼接给定的两个链表的所有节点组成的。
// 题目链接：https://leetcode.cn/problems/merge-two-sorted-lists/
// 原文件  ：src/class010/MergeTwoLists.java
// 编译    ：g++ -std=c++17 -O2 -Wall -c MergeTwoLists.cpp
// 说明    ：LeetCode 模式，无 main。提交 LeetCode 时把类名
//           MergeTwoLists 改成 Solution（原 Java 里就写在 Solution 里）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名（原 Java 里 ListNode 是 MergeTwoLists 的静态内部类；
// 原 Java 的 Solution 也是内部类，这里把 mergeTwoLists 直接放回 MergeTwoLists，
// 提交时把 MergeTwoLists 改名为 Solution 即可）
struct MergeTwoLists {

	// 不要提交这个类
	struct ListNode {
		int val;
		ListNode *next;

		ListNode(int val) : val(val), next(nullptr) {}

		ListNode(int val, ListNode *next) : val(val), next(next) {}
	};

	class Solution {
	public:
		static ListNode *mergeTwoLists(ListNode *head1, ListNode *head2) {
			if (head1 == nullptr || head2 == nullptr) {
				return head1 == nullptr ? head2 : head1;
			}
			// 谁的头更小，谁当新头
			ListNode *head = head1->val <= head2->val ? head1 : head2;
			// cur1 顺着选中的那条链走，cur2 在另一条链上
			ListNode *cur1 = head->next;
			ListNode *cur2 = head == head1 ? head2 : head1;
			ListNode *pre = head;
			while (cur1 != nullptr && cur2 != nullptr) {
				if (cur1->val <= cur2->val) {
					pre->next = cur1;
					cur1 = cur1->next;
				} else {
					pre->next = cur2;
					cur2 = cur2->next;
				}
				pre = pre->next;
			}
			// 把剩下的整条链接上
			pre->next = cur1 != nullptr ? cur1 : cur2;
			return head;
		}
	};

};

// LeetCode 模式：原 Java 没有 main，这里也不写 main