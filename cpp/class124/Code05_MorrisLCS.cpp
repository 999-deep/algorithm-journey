// ============================================================
// 第 124 集【扩展】Morris遍历  ·  Code05_MorrisLCS
// 题目：二叉树的最近公共祖先（LeetCode 236）
//   给定二叉树和树中两个不同节点 o1、o2，返回它们的最近公共祖先。
// 题目链接：https://leetcode.cn/problems/lowest-common-ancestor-of-a-binary-tree/
// 原文件  ：src/class124/Code05_MorrisLCS.java
// 编译    ：g++ -std=c++17 -O2 -Wall -c Code05_MorrisLCS.cpp
//           （LeetCode 模式，无 main，用 -c 只做编译检查）
//
// 提交 LeetCode 时把 struct Code05_MorrisLCS 改名为 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// Morris遍历求两个节点的最低公共祖先
// 测试链接 : https://leetcode.cn/problems/lowest-common-ancestor-of-a-binary-tree/
struct Code05_MorrisLCS {

    // 不提交这个类
    struct TreeNode {
        int val;
        TreeNode* left;
        TreeNode* right;
        TreeNode(int v = 0, TreeNode* l = nullptr, TreeNode* r = nullptr)
            : val(v), left(l), right(r) {}
    };

    // 提交以下的方法
    static TreeNode* lowestCommonAncestor(TreeNode* head, TreeNode* o1, TreeNode* o2) {
        if (preOrder(o1->left, o1, o2) != nullptr || preOrder(o1->right, o1, o2) != nullptr) {
            return o1;
        }
        if (preOrder(o2->left, o1, o2) != nullptr || preOrder(o2->right, o1, o2) != nullptr) {
            return o2;
        }
        TreeNode* left = preOrder(head, o1, o2);
        TreeNode* cur = head;
        TreeNode* mostRight = nullptr;
        TreeNode* lca = nullptr;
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
                } else { // 第二次来到cur
                    mostRight->right = nullptr;
                    if (lca == nullptr) {
                        // 检查left是否在cur左树的右边界上
                        if (rightCheck(cur->left, left)) {
                            // 检查left看看右树里是否有o2
                            if (preOrder(left->right, o1, o2) != nullptr) {
                                lca = left;
                            }
                            left = cur;
                            // 为什么此时检查的是left而不是cur
                            // 因为cur右树上的某些右指针可能没有恢复回来
                            // 需要等右指针恢复回来之后检查才不出错
                            // 所以此时检查的是left而不是cur
                            // 课上已经重点图解了
                        }
                    }
                }
            }
            cur = cur->right;
        }
        // 如果morris遍历结束了还没有收集到答案
        // 此时最后一个left还没有验证，它一定是答案
        return lca != nullptr ? lca : left;
    }

    // 以head为头的树进行先序遍历，o1和o2谁先被找到就返回谁
    static TreeNode* preOrder(TreeNode* head, TreeNode* o1, TreeNode* o2) {
        TreeNode* cur = head;
        TreeNode* mostRight = nullptr;
        TreeNode* ans = nullptr;
        while (cur != nullptr) {
            mostRight = cur->left;
            if (mostRight != nullptr) {
                while (mostRight->right != nullptr && mostRight->right != cur) {
                    mostRight = mostRight->right;
                }
                if (mostRight->right == nullptr) {
                    if (ans == nullptr && (cur == o1 || cur == o2)) {
                        ans = cur;
                    }
                    mostRight->right = cur;
                    cur = cur->left;
                    continue;
                } else {
                    mostRight->right = nullptr;
                }
            } else {
                if (ans == nullptr && (cur == o1 || cur == o2)) {
                    ans = cur;
                }
            }
            cur = cur->right;
        }
        return ans;
    }

    // 以head为头的树遍历右边界，返回是否找到了target
    static bool rightCheck(TreeNode* head, TreeNode* target) {
        while (head != nullptr) {
            if (head == target) {
                return true;
            }
            head = head->right;
        }
        return false;
    }
};