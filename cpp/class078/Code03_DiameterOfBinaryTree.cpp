// ============================================================
// 第 078 集【必备】树型dp-上  ·  Code03_DiameterOfBinaryTree
// 题目：二叉树的直径
//   树的直径 = 任意两节点间最长路径的边数，路径可以不过根。
// 题目链接：https://leetcode.cn/problems/diameter-of-binary-tree/
// 原文件  ：src/class078/Code03_DiameterOfBinaryTree.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_DiameterOfBinaryTree.cpp -o Code03
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 二叉树的直径
// 给你一棵二叉树的根节点，返回该树的直径
// 二叉树的 直径 是指树中任意两个节点之间最长路径的长度
// 这条路径可能经过也可能不经过根节点 root
// 两节点之间路径的 长度 由它们之间边数表示
// 测试链接 : https://leetcode.cn/problems/diameter-of-binary-tree/

// 保留原 Java 类名
struct Code03_DiameterOfBinaryTree {

    // 不要提交这个类
    struct TreeNode {
        int val;
        TreeNode* left;
        TreeNode* right;
        TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
    };

    // 提交如下的方法
    static int diameterOfBinaryTree(TreeNode* root) {
        return f(root).diameter;
    }

    struct Info {
        int diameter;
        int height;

        Info(int a, int b) : diameter(a), height(b) {}
    };

    static Info f(TreeNode* x) {
        if (x == nullptr) {
            return Info(0, 0);
        }
        Info leftInfo = f(x->left);
        Info rightInfo = f(x->right);
        int height = std::max(leftInfo.height, rightInfo.height) + 1;
        int diameter = std::max(leftInfo.diameter, rightInfo.diameter);
        diameter = std::max(diameter, leftInfo.height + rightInfo.height);
        return Info(diameter, height);
    }

};

#ifndef NO_MAIN
// 本地自测：n，随后 n 行 val left right（1 基下标，0 表示空），根为 1 号点
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<Code03_DiameterOfBinaryTree::TreeNode*> node(n + 1, nullptr);
    for (int i = 1; i <= n; i++) node[i] = new Code03_DiameterOfBinaryTree::TreeNode();
    for (int i = 1; i <= n; i++) {
        int v, l, r;
        cin >> v >> l >> r;
        node[i]->val = v;
        if (l) node[i]->left = node[l];
        if (r) node[i]->right = node[r];
    }
    cout << Code03_DiameterOfBinaryTree::diameterOfBinaryTree(n >= 1 ? node[1] : nullptr) << '\n';
    return 0;
}
#endif