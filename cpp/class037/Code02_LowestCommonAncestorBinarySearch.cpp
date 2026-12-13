// ============================================================
// 第 037 集【必备】二叉树高频题目-下-不含树型dp  ·  Code02_LowestCommonAncestorBinarySearch
// 题目：二叉搜索树的最近公共祖先
//   给定搜索二叉树和两个节点 p、q，返回它俩的最近公共祖先。
// 题目链接：https://leetcode.cn/problems/lowest-common-ancestor-of-a-binary-search-tree/
// 原文件  ：src/class037/Code02_LowestCommonAncestorBinarySearch.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_LowestCommonAncestorBinarySearch.cpp -o Code02
// 说明    ：LeetCode 模式。提交时把外层类名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_LowestCommonAncestorBinarySearch {

    // 不提交这个类
    struct TreeNode {
        int val;
        TreeNode* left;
        TreeNode* right;
        TreeNode() : val(0), left(nullptr), right(nullptr) {}
        TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
    };

    // 提交如下的方法
    static TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        // root从上到下
        // 如果先遇到了p，说明p是答案
        // 如果先遇到了q，说明q是答案
        // 如果root在p~q的值之间，不用管p和q谁大谁小，只要root在中间，那么此时的root就是答案
        // 如果root在p~q的值的左侧，那么root往右移动
        // 如果root在p~q的值的右侧，那么root往左移动
        while (root->val != p->val && root->val != q->val) {
            if (std::min(p->val, q->val) < root->val && root->val < std::max(p->val, q->val)) {
                break;
            }
            root = root->val < std::min(p->val, q->val) ? root->right : root->left;
        }
        return root;
    }
};

#ifndef NO_MAIN
// 原 java 是 LeetCode 方法，没有 main。这里做一个最小演示。
int main() {
    using T = Code02_LowestCommonAncestorBinarySearch::TreeNode;
    T* root = new T(6);
    root->left = new T(2);
    root->right = new T(8);
    root->left->left = new T(0);
    root->left->right = new T(4);
    root->right->left = new T(7);
    root->right->right = new T(9);
    root->left->right->left = new T(3);
    root->left->right->right = new T(5);

    T* ans = Code02_LowestCommonAncestorBinarySearch::lowestCommonAncestor(
        root, root->left, root->left->right->right);
    cout << (ans ? ans->val : -1) << '\n';   // 2
    return 0;
}
#endif