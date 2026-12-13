// ============================================================
// 第 012 集【入门】链表入门题目-划分链表  ·  PartitionList
// 题目：分隔链表（LeetCode 86）
//   给你一个链表的头节点 head 和一个特定值 x，对链表进行分隔，
//   使所有 小于 x 的节点都出现在 大于或等于 x 的节点之前，
//   并且保留两个分区中每个节点的初始相对位置。
// 题目链接：https://leetcode.cn/problems/partition-list/
// 原文件  ：src/class012/PartitionList.java
// 编译    ：g++ -std=c++17 -O2 -Wall PartitionList.cpp -o PartitionList
//
// 提交 LeetCode 时把 struct PartitionList 改名为 Solution。
// 原 java 里 Solution 是 PartitionList 的内部类，这里把它的静态方法
// 提升到外层 struct 上，类名依旧保留 PartitionList，避免和 tests.cpp
// 里其它题的同名类冲突。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 给你一个链表的头节点 head 和一个特定值 x
// 请你对链表进行分隔，使得所有 小于 x 的节点都出现在 大于或等于 x 的节点之前。
// 你应当 保留 两个分区中每个节点的初始相对位置
// 测试链接 : https://leetcode.cn/problems/partition-list/
struct PartitionList {

    // 不要提交这个类
    struct ListNode {
        int val;
        ListNode* next;

        ListNode(int val) : val(val), next(nullptr) {}

        ListNode(int val, ListNode* next) : val(val), next(next) {}
    };

    static ListNode* partition(ListNode* head, int x) {
        ListNode* leftHead = nullptr;
        ListNode* leftTail = nullptr;    // < x的区域
        ListNode* rightHead = nullptr;
        ListNode* rightTail = nullptr;   // >=x的区域
        ListNode* next = nullptr;
        while (head != nullptr) {
            next = head->next;
            head->next = nullptr;
            if (head->val < x) {
                if (leftHead == nullptr) {
                    leftHead = head;
                } else {
                    leftTail->next = head;
                }
                leftTail = head;
            } else {
                if (rightHead == nullptr) {
                    rightHead = head;
                } else {
                    rightTail->next = head;
                }
                rightTail = head;
            }
            head = next;
        }
        if (leftHead == nullptr) {
            return rightHead;
        }
        // < x的区域有内容！
        leftTail->next = rightHead;
        return leftHead;
    }
};

#ifndef NO_MAIN
// LeetCode 提交时不需要 main，这里给出本地跑样例的入口：
// 输入 n、x 和 n 个整数，输出分隔后的链表
int main() {
    int n, x;
    while (cin >> n >> x) {
        PartitionList::ListNode dummy(0);
        PartitionList::ListNode* tail = &dummy;
        for (int i = 0; i < n; i++) {
            int v;
            cin >> v;
            tail->next = new PartitionList::ListNode(v);
            tail = tail->next;
        }
        PartitionList::ListNode* res = PartitionList::partition(dummy.next, x);
        bool first = true;
        for (PartitionList::ListNode* p = res; p != nullptr; p = p->next) {
            if (!first) {
                cout << " ";
            }
            cout << p->val;
            first = false;
        }
        cout << "\n";
    }
    return 0;
}
#endif