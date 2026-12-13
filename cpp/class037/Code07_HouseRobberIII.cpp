// ============================================================
// 第 037 集【必备】二叉树高频题目-下-不含树型dp  ·  Code07_HouseRobberIII
// 题目：打家劫舍 III
//   二叉树上的打家劫舍：相邻（父子）节点不能同时偷，求最大收益。
// 题目链接：https://leetcode.cn/problems/house-robber-iii/
// 原文件  ：src/class037/Code07_HouseRobberIII.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_HouseRobberIII.cpp -o Code07
// 说明    ：LeetCode 模式。提交时把外层类名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code07_HouseRobberIII {

    // 不提交这个类
    struct TreeNode {
        int val;
        TreeNode* left;
        TreeNode* right;
        TreeNode() : val(0), left(nullptr), right(nullptr) {}
        TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
    };

    // 提交如下的方法
    static int rob(TreeNode* root) {
        f(root);
        return std::max(yes, no);
    }

    // 全局变量，完成了X子树的遍历，返回之后
    // yes变成，X子树在偷头节点的情况下，最大的收益
    inline static int yes = 0;

    // 全局变量，完成了X子树的遍历，返回之后
    // no变成，X子树在不偷头节点的情况下，最大的收益
    inline static int no = 0;

    static void f(TreeNode* root) {
        if (root == nullptr) {
            yes = 0;
            no = 0;
        } else {
            int y = root->val;
            int n = 0;
            f(root->left);
            y += no;                 // 偷了 root，左孩子就不能偷
            n += std::max(yes, no);  // 不偷 root，左孩子偷不偷都行
            f(root->right);
            y += no;
            n += std::max(yes, no);
            yes = y;
            no = n;
        }
    }
};

#ifndef NO_MAIN
// 原 java 是 LeetCode 方法，没有 main。这里做一个最小演示。
int main() {
    using T = Code07_HouseRobberIII::TreeNode;
    T* root = new T(3);
    root->left = new T(2);
    root->right = new T(3);
    root->left->right = new T(3);
    root->right->right = new T(1);
    cout << Code07_HouseRobberIII::rob(root) << '\n';   // 7
    return 0;
}
#endif