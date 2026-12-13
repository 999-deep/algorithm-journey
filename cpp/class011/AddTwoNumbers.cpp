// ============================================================
// 第 011 集【入门】链表入门题目-两个链表相加  ·  AddTwoNumbers
// 题目：两数相加（Add Two Numbers）
//   两个非空链表表示两个非负整数，每位数字按「逆序」存储，每节点一位数字，
//   求两数之和，并以同样的逆序链表形式返回。
//   除数字 0 之外，两个数都不会以 0 开头。
// 题目链接：https://leetcode.cn/problems/add-two-numbers/
// 原文件  ：src/class011/AddTwoNumbers.java
// 编译    ：g++ -std=c++17 -O2 -Wall AddTwoNumbers.cpp -o AddTwoNumbers
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名（Java 的 AddTwoNumbers 里嵌套了 ListNode / Solution，
// 这里同样嵌套，保证调用路径一致）
struct AddTwoNumbers {

    // 不要提交这个类（Java 注释原话）
    struct ListNode {
        int val;
        ListNode* next;

        ListNode(int val) : val(val), next(nullptr) {}

        ListNode(int val, ListNode* next) : val(val), next(next) {}
    };

    // 提交 LeetCode 时把类名改成 Solution（LeetCode 只认 Solution::addTwoNumbers），
    // ListNode 也要挪到全局。
    struct Solution {

        // 也可以复用老链表
        // 不过这个实现没有这么做，都是生成的新节点(为了教学好懂)
        static ListNode* addTwoNumbers(ListNode* h1, ListNode* h2) {
            ListNode* ans = nullptr;
            ListNode* cur = nullptr;
            int carry = 0;
            // Java 的 for 头里声明了 sum / val，C++ 里同样放在 for 头里
            for (int sum, val; // 声明变量
                 h1 != nullptr || h2 != nullptr; // 终止条件
                 h1 = h1 == nullptr ? nullptr : h1->next, // 每一步h1的跳转
                 h2 = h2 == nullptr ? nullptr : h2->next // 每一步h2的跳转
                 ) {

                sum = (h1 == nullptr ? 0 : h1->val)
                        + (h2 == nullptr ? 0 : h2->val)
                        + carry;

                val = sum % 10;
                carry = sum / 10;
                if (ans == nullptr) {
                    ans = new ListNode(val);
                    cur = ans;
                } else {
                    cur->next = new ListNode(val);
                    cur = cur->next;
                }
            }
            if (carry == 1) {
                cur->next = new ListNode(1);
            }
            return ans;
        }

    };

};

#ifndef NO_MAIN
// 本集原 java 是 LeetCode 模式、没有 main。这里的 main 只是为了让本文件
// 能单独编译成 exe 做本地验证：按「n 位数字... m 位数字...」读逆序链表，输出和。
// 提交时删掉即可。
int main() {
    auto readList = []() -> AddTwoNumbers::ListNode* {
        int n;
        if (!(cin >> n)) return nullptr;
        AddTwoNumbers::ListNode* head = nullptr;
        AddTwoNumbers::ListNode* tail = nullptr;
        for (int i = 0; i < n; i++) {
            int v;
            cin >> v;
            if (head == nullptr) {
                head = tail = new AddTwoNumbers::ListNode(v);
            } else {
                tail->next = new AddTwoNumbers::ListNode(v);
                tail = tail->next;
            }
        }
        return head;
    };

    AddTwoNumbers::ListNode* h1 = readList();
    AddTwoNumbers::ListNode* h2 = readList();
    AddTwoNumbers::ListNode* ans = AddTwoNumbers::Solution::addTwoNumbers(h1, h2);

    bool first = true;
    for (AddTwoNumbers::ListNode* p = ans; p != nullptr; p = p->next) {
        if (!first) cout << ' ';
        first = false;
        cout << p->val;
    }
    cout << '\n';
    return 0;
}
#endif