// ============================================================
// 第 017 集【入门】二叉树及其三种序的递归实现  ·  BinaryTreeTraversalRecursion
// 题目：递归序与二叉树先序 / 中序 / 后序遍历（递归版）
//   递归序：每个节点在递归过程中都会被「经过」三次（进入时、左子树回来时、
//   右子树回来时）。先序取第 1 次、中序取第 2 次、后序取第 3 次，就是三序遍历。
// 题目链接：无（课堂演示代码，原 java 未给 OJ 链接）
// 原文件  ：src/class017/BinaryTreeTraversalRecursion.java
// 编译    ：g++ -std=c++17 -O2 -Wall BinaryTreeTraversalRecursion.cpp -o BinaryTreeTraversal
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct BinaryTreeTraversalRecursion {

    struct TreeNode {
        int val;
        TreeNode *left;
        TreeNode *right;

        // 原 java 的字段默认是 null，C++ 的指针不会自动置空，必须在构造里显式给 nullptr
        TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
    };

    // 递归基本样子，用来理解递归序
    static void f(TreeNode *head) {
        if (head == nullptr) {
            return;
        }
        // 1
        f(head->left);
        // 2
        f(head->right);
        // 3
    }

    // 先序打印所有节点，递归版
    static void preOrder(TreeNode *head) {
        if (head == nullptr) {
            return;
        }
        cout << head->val << " ";
        preOrder(head->left);
        preOrder(head->right);
    }

    // 中序打印所有节点，递归版
    static void inOrder(TreeNode *head) {
        if (head == nullptr) {
            return;
        }
        inOrder(head->left);
        cout << head->val << " ";
        inOrder(head->right);
    }

    // 后序打印所有节点，递归版
    static void posOrder(TreeNode *head) {
        if (head == nullptr) {
            return;
        }
        posOrder(head->left);
        posOrder(head->right);
        cout << head->val << " ";
    }
};

#ifndef NO_MAIN
int main() {
    using Tree = BinaryTreeTraversalRecursion;
    Tree::TreeNode *head = new Tree::TreeNode(1);
    head->left = new Tree::TreeNode(2);
    head->right = new Tree::TreeNode(3);
    head->left->left = new Tree::TreeNode(4);
    head->left->right = new Tree::TreeNode(5);
    head->right->left = new Tree::TreeNode(6);
    head->right->right = new Tree::TreeNode(7);

    Tree::preOrder(head);
    cout << "\n";
    cout << "先序遍历递归版" << "\n";

    Tree::inOrder(head);
    cout << "\n";
    cout << "中序遍历递归版" << "\n";

    Tree::posOrder(head);
    cout << "\n";
    cout << "后序遍历递归版" << "\n";

    return 0;
}
#endif