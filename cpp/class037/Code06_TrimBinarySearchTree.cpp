// ============================================================
// 第 037 集【必备】二叉树高频题目-下-不含树型dp  ·  Code06_TrimBinarySearchTree
// 题目：修剪二叉搜索树
//   只保留节点值落在 [low, high] 内的节点，返回新的根。
// 题目链接：https://leetcode.cn/problems/trim-a-binary-search-tree/
// 原文件  ：src/class037/Code06_TrimBinarySearchTree.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_TrimBinarySearchTree.cpp -o Code06
// 说明    ：LeetCode 模式。提交时把外层类名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_TrimBinarySearchTree {

    // 不提交这个类
    struct TreeNode {
        int val;
        TreeNode* left;
        TreeNode* right;
        TreeNode() : val(0), left(nullptr), right(nullptr) {}
        TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
    };

    // 提交以下的方法
    // [low, high]
    static TreeNode* trimBST(TreeNode* cur, int low, int high) {
        if (cur == nullptr) {
            return nullptr;
        }
        if (cur->val < low) {
            // 当前节点太小，整棵左子树都更小，直接去右子树里剪
            return trimBST(cur->right, low, high);
        }
        if (cur->val > high) {
            // 当前节点太大，整棵右子树都更大，直接去左子树里剪
            return trimBST(cur->left, low, high);
        }
        // cur在范围中
        cur->left = trimBST(cur->left, low, high);
        cur->right = trimBST(cur->right, low, high);
        return cur;
    }
};

#ifndef NO_MAIN
// 原 java 是 LeetCode 方法，没有 main。这里做一个最小演示。
int main() {
    using T = Code06_TrimBinarySearchTree::TreeNode;
    T* root = new T(1);
    root->left = new T(0);
    root->right = new T(2);
    T* ans = Code06_TrimBinarySearchTree::trimBST(root, 1, 2);
    cout << (ans ? ans->val : -1) << '\n';   // 1
    return 0;
}
#endif