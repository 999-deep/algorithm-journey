// ============================================================
// 第 101 集【扩展】KMP算法相关题目  ·  Code03_LinkedListInBinaryTree
// 题目：二叉树中的链表（LeetCode 1367. Linked List in Binary Tree）
//   给你一棵以root为根的二叉树、一个以head为头的链表
//   在二叉树中，有很多一直向下的路径
//   如果某个路径上的数值等于以head为头的整个链表
//   返回True，否则返回False
// 题目链接：https://leetcode.cn/problems/linked-list-in-binary-tree/
// 原文件  ：src/class101/Code03_LinkedListInBinaryTree.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_LinkedListInBinaryTree.cpp -o Code03
// 提交 LeetCode 时把类名改成 Solution，并删掉本文件里的 ListNode / TreeNode
// （LeetCode 已自带这两个类），只保留 isSubPath 即可。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_LinkedListInBinaryTree {

    // 不要提交这个类（LeetCode 自带）
    struct ListNode {
        int val;
        ListNode *next;
        ListNode() : val(0), next(nullptr) {}
        ListNode(int v) : val(v), next(nullptr) {}
        ListNode(int v, ListNode *n) : val(v), next(n) {}
    };

    // 不要提交这个类（LeetCode 自带）
    struct TreeNode {
        int val;
        TreeNode *left;
        TreeNode *right;
        TreeNode() : val(0), left(nullptr), right(nullptr) {}
        TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
        TreeNode(int v, TreeNode *l, TreeNode *r) : val(v), left(l), right(r) {}
    };

    // 提交以下正式方法
    // 时间复杂度O(n + m)
    static bool isSubPath(ListNode *head, TreeNode *root) {
        int m = 0;
        ListNode *tmp = head;
        while (tmp != nullptr) {
            m++;
            tmp = tmp->next;
        }
        vector<int> s2(m);
        m = 0;
        while (head != nullptr) {
            s2[m++] = head->val;
            head = head->next;
        }
        vector<int> nxt = nextArray(s2, m);
        return find(s2, nxt, root, 0);
    }

    // 二叉树来到cur节点了
    // 链表比对的位置来到i位置
    // 利用链表的next数组加速匹配
    // 返回是否能把链表整体匹配出来
    static bool find(vector<int> &s2, vector<int> &nxt, TreeNode *cur, int i) {
        if (i == (int) s2.size()) {
            return true;
        }
        if (cur == nullptr) {
            return false;
        }
        // 当前来到cur节点, 一开始的i是父亲节点给的
        // 但是要修正，找到配成的位置
        // 均摊下来，时间复杂度O(1)
        while (i >= 0 && cur->val != s2[i]) {
            i = nxt[i];
        }
        return find(s2, nxt, cur->left, i + 1) || find(s2, nxt, cur->right, i + 1);
    }

    static vector<int> nextArray(vector<int> &s, int m) {
        if (m == 1) {
            return vector<int>{-1};
        }
        vector<int> nxt(m);
        nxt[0] = -1;
        nxt[1] = 0;
        int i = 2, cn = 0;
        while (i < m) {
            if (s[i - 1] == s[cn]) {
                nxt[i++] = ++cn;
            } else if (cn > 0) {
                cn = nxt[cn];
            } else {
                nxt[i++] = 0;
            }
        }
        return nxt;
    }
};

#ifndef NO_MAIN
// 手测：树 [1,4,4,null,2,2,null,1,null,6,8,null,null,null,null,1,3]
// 链表 4 -> 2 -> 8，答案 true
int main() {
    using Tree = Code03_LinkedListInBinaryTree;
    Tree::TreeNode *root = new Tree::TreeNode(1);
    root->left = new Tree::TreeNode(4);
    root->right = new Tree::TreeNode(4);
    root->left->right = new Tree::TreeNode(2);
    root->left->right->left = new Tree::TreeNode(1);
    root->right->left = new Tree::TreeNode(2);
    root->right->left->left = new Tree::TreeNode(6);
    root->right->left->right = new Tree::TreeNode(8);
    root->right->left->right->left = new Tree::TreeNode(1);
    root->right->left->right->right = new Tree::TreeNode(3);

    Tree::ListNode *head = new Tree::ListNode(4, new Tree::ListNode(2, new Tree::ListNode(8)));
    cout << (Tree::isSubPath(head, root) ? "true" : "false") << "\n";
    return 0;
}
#endif