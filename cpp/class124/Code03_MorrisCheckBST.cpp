// ============================================================
// 第 124 集【扩展】Morris遍历  ·  Code03_MorrisCheckBST
// 题目：验证二叉搜索树（LeetCode 98）
//   判断一棵二叉树是否为严格 BST（左子树全部小于根，右子树全部大于根）。
// 题目链接：https://leetcode.cn/problems/validate-binary-search-tree/
// 原文件  ：src/class124/Code03_MorrisCheckBST.java
// 编译    ：g++ -std=c++17 -O2 -Wall -c Code03_MorrisCheckBST.cpp
//           （LeetCode 模式，无 main，用 -c 只做编译检查）
//
// 提交 LeetCode 时把 struct Code03_MorrisCheckBST 改名为 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// Morris遍历判断搜索二叉树
// 测试链接 : https://leetcode.cn/problems/validate-binary-search-tree/
struct Code03_MorrisCheckBST {

    // 不提交这个类
    struct TreeNode {
        int val;
        TreeNode* left;
        TreeNode* right;
        TreeNode(int v = 0, TreeNode* l = nullptr, TreeNode* r = nullptr)
            : val(v), left(l), right(r) {}
    };

    // 提交如下的方法
    static bool isValidBST(TreeNode* head) {
        TreeNode* cur = head;
        TreeNode* mostRight = nullptr;
        // 前一个遍历的节点
        TreeNode* pre = nullptr;
        bool ans = true;
        while (cur != nullptr) {
            mostRight = cur->left;
            if (mostRight != nullptr) {
                while (mostRight->right != nullptr && mostRight->right != cur) {
                    mostRight = mostRight->right;
                }
                if (mostRight->right == nullptr) {
                    mostRight->right = cur;
                    cur = cur->left;
                    continue;
                } else {
                    mostRight->right = nullptr;
                }
            }
            if (pre != nullptr && pre->val >= cur->val) {
                ans = false;
            }
            pre = cur;
            cur = cur->right;
        }
        return ans;
    }
};