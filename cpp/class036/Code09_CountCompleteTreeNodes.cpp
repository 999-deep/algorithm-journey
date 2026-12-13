// ============================================================
// 第 036 集【必备】二叉树高频题目-上-不含树型dp  ·  Code09_CountCompleteTreeNodes
// 题目：求完全二叉树的节点个数（LeetCode 222）
//   普通数节点是 O(n)，利用「完全二叉树」可以做到 O(log^2 n)：
//   设整棵树高度 h（最左路径层数）。看右子树的最左节点扎到第几层：
//   - 扎到 h：右子树是满的（高度 h-level），左边那半满，直接算出来 + 递归右树；
//   - 没扎到 h：左子树是满的（高度 h-level-1），右边那半满，直接算出来 + 递归左树。
// 题目链接：https://leetcode.cn/problems/count-complete-tree-nodes/
// 原文件  ：src/class036/Code09_CountCompleteTreeNodes.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code09_CountCompleteTreeNodes.cpp -o Code09
// 提交 LeetCode 时把类名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code09_CountCompleteTreeNodes {

    // 不提交这个类
    struct TreeNode {
        int val;
        TreeNode *left;
        TreeNode *right;

        TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
    };

    // 提交如下的方法
    static int countNodes(TreeNode *head) {
        if (head == nullptr) {
            return 0;
        }
        return f(head, 1, mostLeft(head, 1));
    }

    // cur : 当前来到的节点
    // level :  当前来到的节点在第几层
    // h : 整棵树的高度，不是cur这棵子树的高度
    // 求 : cur这棵子树上有多少节点
    static int f(TreeNode *cur, int level, int h) {
        if (level == h) {
            return 1;
        }
        if (mostLeft(cur->right, level + 1) == h) {
            // cur右树上的最左节点，扎到了最深层
            return (1 << (h - level)) + f(cur->right, level + 1, h);
        } else {
            // cur右树上的最左节点，没扎到最深层
            return (1 << (h - level - 1)) + f(cur->left, level + 1, h);
        }
    }

    // 当前节点是cur，并且它在level层
    // 返回从cur开始不停往左，能扎到几层
    static int mostLeft(TreeNode *cur, int level) {
        while (cur != nullptr) {
            level++;
            cur = cur->left;
        }
        return level - 1;
    }
};

#ifndef NO_MAIN
int main() {
    using Tree = Code09_CountCompleteTreeNodes;
    Tree::TreeNode *head = new Tree::TreeNode(1);
    head->left = new Tree::TreeNode(2);
    head->right = new Tree::TreeNode(3);
    head->left->left = new Tree::TreeNode(4);
    head->left->right = new Tree::TreeNode(5);
    head->right->left = new Tree::TreeNode(6);
    cout << Tree::countNodes(head) << "\n"; // 6
    return 0;
}
#endif