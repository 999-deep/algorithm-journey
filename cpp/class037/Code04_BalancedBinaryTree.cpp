// ============================================================
// 第 037 集【必备】二叉树高频题目-下-不含树型dp  ·  Code04_BalancedBinaryTree
// 题目：平衡二叉树
//   判断每个节点的左右子树高度差是否都不超过 1。
// 题目链接：https://leetcode.cn/problems/balanced-binary-tree/
// 原文件  ：src/class037/Code04_BalancedBinaryTree.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_BalancedBinaryTree.cpp -o Code04
// 说明    ：LeetCode 模式。提交时把外层类名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_BalancedBinaryTree {

    // 不提交这个类
    struct TreeNode {
        int val;
        TreeNode* left;
        TreeNode* right;
        TreeNode() : val(0), left(nullptr), right(nullptr) {}
        TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
    };

    // 提交如下的方法
    // 原 java 是 public static boolean balance;
    // 类内静态成员用 inline static（C++17），避免类外再定义一次。
    inline static bool balance = true;

    static bool isBalanced(TreeNode* root) {
        // balance是全局变量，所有调用过程共享
        // 所以每次判断开始时，设置为true
        balance = true;
        height(root);
        return balance;
    }

    // 一旦发现不平衡，返回什么高度已经不重要了
    static int height(TreeNode* cur) {
        if (!balance || cur == nullptr) {
            return 0;
        }
        int lh = height(cur->left);
        int rh = height(cur->right);
        if (std::abs(lh - rh) > 1) {
            balance = false;
        }
        return std::max(lh, rh) + 1;
    }
};

#ifndef NO_MAIN
// 原 java 是 LeetCode 方法，没有 main。这里做一个最小演示。
int main() {
    using T = Code04_BalancedBinaryTree::TreeNode;
    T* root = new T(3);
    root->left = new T(9);
    root->right = new T(20);
    root->right->left = new T(15);
    root->right->right = new T(7);
    cout << (Code04_BalancedBinaryTree::isBalanced(root) ? "true" : "false") << '\n';   // true
    return 0;
}
#endif