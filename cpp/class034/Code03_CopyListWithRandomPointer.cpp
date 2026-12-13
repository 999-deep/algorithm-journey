// ============================================================
// 第 034 集【必备】链表高频题目和必备技巧  ·  Code03_CopyListWithRandomPointer
// 题目：复制带随机指针的链表
//   每个节点有 val / next / random 三个域，深拷贝出一条新链表，
//   新节点的 random 要指向新链表里对应的节点。
// 题目链接：https://leetcode.cn/problems/copy-list-with-random-pointer/
// 原文件  ：src/class034/Code03_CopyListWithRandomPointer.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_CopyListWithRandomPointer.cpp -o Code03
// 说明    ：LeetCode 模式（函数题）。提交时把 struct Code03_CopyListWithRandomPointer
//           改名 Solution，Node 用题面自带的、不要提交。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_CopyListWithRandomPointer {

    // 不要提交这个类
    struct Node {
        int val;
        Node* next;
        Node* random;
        Node(int v = 0) : val(v), next(nullptr), random(nullptr) {}
    };

    // 提交如下的方法
    static Node* copyRandomList(Node* head) {
        if (head == nullptr) {
            return nullptr;
        }
        Node* cur = head;
        Node* next = nullptr;
        // 1 -> 2 -> 3 -> ...
        // 变成 : 1 -> 1' -> 2 -> 2' -> 3 -> 3' -> ...
        while (cur != nullptr) {
            next = cur->next;
            cur->next = new Node(cur->val);
            cur->next->next = next;
            cur = next;
        }
        cur = head;
        Node* copy = nullptr;
        // 利用上面新老节点的结构关系，设置每一个新节点的random指针
        while (cur != nullptr) {
            next = cur->next->next;
            copy = cur->next;
            copy->random = cur->random != nullptr ? cur->random->next : nullptr;
            cur = next;
        }
        Node* ans = head->next;
        cur = head;
        // 新老链表分离 : 老链表重新连在一起，新链表重新连在一起
        while (cur != nullptr) {
            next = cur->next->next;
            copy = cur->next;
            cur->next = next;
            copy->next = next != nullptr ? next->next : nullptr;
            cur = next;
        }
        // 返回新链表的头节点
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    using Node = Code03_CopyListWithRandomPointer::Node;
    // 7 -> 13 -> 11，random: 7 指向 11，13 指向 7，11 指向 nullptr
    Node* n1 = new Node(7);
    Node* n2 = new Node(13);
    Node* n3 = new Node(11);
    n1->next = n2;
    n2->next = n3;
    n1->random = n3;
    n2->random = n1;

    Node* copy = Code03_CopyListWithRandomPointer::copyRandomList(n1);
    for (Node* p = copy; p != nullptr; p = p->next) {
        cout << p->val << "(random=" << (p->random ? p->random->val : -1) << ") ";
    }
    cout << '\n';   // 7(random=11) 13(random=7) 11(random=-1)
    return 0;
}
#endif