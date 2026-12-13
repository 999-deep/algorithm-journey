// ============================================================
// 第 124 集【扩展】Morris遍历  ·  Code02_MorrisPostorder
// 题目：二叉树的后序遍历（LeetCode 145）
//   Morris 序列里，凡是能第二次回到的节点 cur，在第二次回到时
//   逆序收集 cur 左树的右边界；循环结束后再逆序收集整棵树的右边界。
// 题目链接：https://leetcode.cn/problems/binary-tree-postorder-traversal/
// 原文件  ：src/class124/Code02_MorrisPostorder.java
// 编译    ：g++ -std=c++17 -O2 -Wall -c Code02_MorrisPostorder.cpp
//           （LeetCode 模式，无 main，用 -c 只做编译检查）
//
// 提交 LeetCode 时把 struct Code02_MorrisPostorder 改名为 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// Morris遍历实现后序遍历
// 测试链接 : https://leetcode.cn/problems/binary-tree-postorder-traversal/
struct Code02_MorrisPostorder {

    // 不提交这个类
    struct TreeNode {
        int val;
        TreeNode* left;
        TreeNode* right;
        TreeNode(int v = 0, TreeNode* l = nullptr, TreeNode* r = nullptr)
            : val(v), left(l), right(r) {}
    };

    // 提交如下的方法
    static vector<int> postorderTraversal(TreeNode* head) {
        vector<int> ans;
        morrisPostorder(head, ans);
        return ans;
    }

    static void morrisPostorder(TreeNode* head, vector<int>& ans) {
        TreeNode* cur = head;
        TreeNode* mostRight = nullptr;
        while (cur != nullptr) {
            mostRight = cur->left;
            if (mostRight != nullptr) { // cur有左树
                // 找到左树最右节点
                // 注意左树最右节点的右指针可能指向空，也可能指向cur
                while (mostRight->right != nullptr && mostRight->right != cur) {
                    mostRight = mostRight->right;
                }
                // 判断左树最右节点的右指针状态
                if (mostRight->right == nullptr) { // 第一次到达
                    mostRight->right = cur;
                    cur = cur->left;
                    continue;
                } else { // 第二次到达
                    mostRight->right = nullptr;
                    collect(cur->left, ans);
                }
            }
            cur = cur->right;
        }
        collect(head, ans);
    }

    // 以head为头的子树，树的右边界逆序收集
    static void collect(TreeNode* head, vector<int>& ans) {
        TreeNode* tail = reverse(head);
        TreeNode* cur = tail;
        while (cur != nullptr) {
            ans.push_back(cur->val);
            cur = cur->right;
        }
        reverse(tail);
    }

    // 从from出发，类似单链表翻转，去翻转right指针的方向
    static TreeNode* reverse(TreeNode* from) {
        TreeNode* pre = nullptr;
        TreeNode* next = nullptr;
        while (from != nullptr) {
            next = from->right;
            from->right = pre;
            pre = from;
            from = next;
        }
        return pre;
    }
};