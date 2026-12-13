// ============================================================
// 第 036 集【必备】二叉树高频题目-上-不含树型dp  ·  Code08_CompletenessOfBinaryTree
// 题目：验证完全二叉树（LeetCode 958）
//   完全二叉树：除了最后一层，其它层都满；最后一层的节点全部靠左连续。
//   用层序遍历判两件事：
//   1. 任何一个节点「有右孩子却没有左孩子」→ 不是完全二叉树；
//   2. 一旦遇到过「孩子不双全」的节点，它后面所有节点都必须是叶节点。
// 题目链接：https://leetcode.cn/problems/check-completeness-of-a-binary-tree/
// 原文件  ：src/class036/Code08_CompletenessOfBinaryTree.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code08_CompletenessOfBinaryTree.cpp -o Code08
// 提交 LeetCode 时把类名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code08_CompletenessOfBinaryTree {

    // 不提交这个类
    struct TreeNode {
        int val;
        TreeNode *left;
        TreeNode *right;

        TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
    };

    // 提交以下的方法
    // 如果测试数据量变大了就修改这个值
    static const int MAXN = 101;

    inline static TreeNode *queue[MAXN];

    inline static int l, r;

    static bool isCompleteTree(TreeNode *h) {
        if (h == nullptr) {
            return true;
        }
        l = r = 0;
        queue[r++] = h;
        // 是否遇到过左右两个孩子不双全的节点
        bool leaf = false;
        while (l < r) {
            h = queue[l++];
            if ((h->left == nullptr && h->right != nullptr) || (leaf && (h->left != nullptr || h->right != nullptr))) {
                return false;
            }
            if (h->left != nullptr) {
                queue[r++] = h->left;
            }
            if (h->right != nullptr) {
                queue[r++] = h->right;
            }
            if (h->left == nullptr || h->right == nullptr) {
                leaf = true;
            }
        }
        return true;
    }
};

#ifndef NO_MAIN
int main() {
    using Tree = Code08_CompletenessOfBinaryTree;
    Tree::TreeNode *head = new Tree::TreeNode(1);
    head->left = new Tree::TreeNode(2);
    head->right = new Tree::TreeNode(3);
    head->left->left = new Tree::TreeNode(4);
    head->left->right = new Tree::TreeNode(5);
    head->right->left = new Tree::TreeNode(6);
    cout << (Tree::isCompleteTree(head) ? "true" : "false") << "\n"; // true
    return 0;
}
#endif