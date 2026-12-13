// ============================================================
// 第 037 集【必备】二叉树高频题目-下-不含树型dp  ·  Code03_PathSumII
// 题目：路径总和 II
//   找出所有「从根到叶」路径上节点值之和等于 aim 的路径。
// 题目链接：https://leetcode.cn/problems/path-sum-ii/
// 原文件  ：src/class037/Code03_PathSumII.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_PathSumII.cpp -o Code03
// 说明    ：LeetCode 模式。提交时把外层类名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_PathSumII {

    // 不提交这个类
    struct TreeNode {
        int val;
        TreeNode* left;
        TreeNode* right;
        TreeNode() : val(0), left(nullptr), right(nullptr) {}
        TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
    };

    // 提交如下的方法
    static vector<vector<int>> pathSum(TreeNode* root, int aim) {
        vector<vector<int>> ans;
        if (root != nullptr) {
            vector<int> path;
            f(root, aim, 0, path, ans);
        }
        return ans;
    }

    static void f(TreeNode* cur, int aim, int sum, vector<int>& path, vector<vector<int>>& ans) {
        if (cur->left == nullptr && cur->right == nullptr) {
            // 叶节点
            if (cur->val + sum == aim) {
                path.push_back(cur->val);
                copy(path, ans);
                path.pop_back();      // 原 java：path.remove(path.size() - 1)
            }
        } else {
            // 不是叶节点
            path.push_back(cur->val);
            if (cur->left != nullptr) {
                f(cur->left, aim, sum + cur->val, path, ans);
            }
            if (cur->right != nullptr) {
                f(cur->right, aim, sum + cur->val, path, ans);
            }
            path.pop_back();
        }
    }

    static void copy(vector<int>& path, vector<vector<int>>& ans) {
        // 原 java 手动 for 循环复制一份，C++ 里 vector 的拷贝构造等价
        ans.push_back(path);
    }
};

#ifndef NO_MAIN
// 原 java 是 LeetCode 方法，没有 main。这里做一个最小演示。
int main() {
    using T = Code03_PathSumII::TreeNode;
    T* root = new T(5);
    root->left = new T(4);
    root->right = new T(8);
    root->left->left = new T(11);
    root->left->left->left = new T(7);
    root->left->left->right = new T(2);
    root->right->left = new T(13);
    root->right->right = new T(4);
    root->right->right->left = new T(5);
    root->right->right->right = new T(1);

    auto ans = Code03_PathSumII::pathSum(root, 22);
    for (auto& p : ans) {
        for (int i = 0; i < (int)p.size(); ++i) {
            cout << (i ? " " : "") << p[i];
        }
        cout << '\n';
    }
    return 0;
}
#endif