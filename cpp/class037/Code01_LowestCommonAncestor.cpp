// ============================================================
// 第 037 集【必备】二叉树高频题目-下-不含树型dp  ·  Code01_LowestCommonAncestor
// 题目：二叉树的最近公共祖先
//   给定普通二叉树和两个节点 p、q，返回它俩的最近公共祖先。
// 题目链接：https://leetcode.cn/problems/lowest-common-ancestor-of-a-binary-tree/
// 原文件  ：src/class037/Code01_LowestCommonAncestor.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_LowestCommonAncestor.cpp -o Code01
// 说明    ：LeetCode 模式。提交时把外层类名改成 Solution，
//           并去掉 TreeNode 定义（用题目自带的）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_LowestCommonAncestor {

    // 不提交这个类
    // 原 java 是 public static class TreeNode
    // 注意：这里把它嵌在外层 struct 里，名字仍然是 TreeNode，
    //      从外面访问写作 Code01_LowestCommonAncestor::TreeNode，
    //      这样本集多个 cpp 都被 tests.cpp include 时不会重名。
    struct TreeNode {
        int val;
        TreeNode* left;
        TreeNode* right;
        TreeNode() : val(0), left(nullptr), right(nullptr) {}
        TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
    };

    // 提交如下的方法
    static TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        if (root == nullptr || root == p || root == q) {
            // 遇到空，或者p，或者q，直接返回
            return root;
        }
        TreeNode* l = lowestCommonAncestor(root->left, p, q);
        TreeNode* r = lowestCommonAncestor(root->right, p, q);
        if (l != nullptr && r != nullptr) {
            // 左树也搜到，右树也搜到，返回root
            return root;
        }
        if (l == nullptr && r == nullptr) {
            // 都没搜到返回空
            return nullptr;
        }
        // l和r一个为空，一个不为空
        // 返回不空的那个
        return l != nullptr ? l : r;
    }
};

#ifndef NO_MAIN
// 原 java 是 LeetCode 方法，没有 main。
// 这里给一个最小演示：建一棵小树，查 4、5 的最近公共祖先。
int main() {
    using T = Code01_LowestCommonAncestor::TreeNode;
    T* root = new T(3);
    root->left = new T(5);
    root->right = new T(1);
    root->left->left = new T(6);
    root->left->right = new T(2);
    root->right->left = new T(0);
    root->right->right = new T(8);
    root->left->right->left = new T(7);
    root->left->right->right = new T(4);

    T* ans = Code01_LowestCommonAncestor::lowestCommonAncestor(
        root, root->left, root->left->right->right);
    cout << (ans ? ans->val : -1) << '\n';   // 5
    return 0;
}
#endif