// ============================================================
// 第 124 集【扩展】Morris遍历  ·  Code04_MorrisMinimumDepth
// 题目：二叉树的最小深度（LeetCode 111）
//   最小深度是从根节点到最近的叶子节点的节点数。空树最小深度为 0。
// 题目链接：https://leetcode.cn/problems/minimum-depth-of-binary-tree/
// 原文件  ：src/class124/Code04_MorrisMinimumDepth.java
// 编译    ：g++ -std=c++17 -O2 -Wall -c Code04_MorrisMinimumDepth.cpp
//           （LeetCode 模式，无 main，用 -c 只做编译检查）
//
// 提交 LeetCode 时把 struct Code04_MorrisMinimumDepth 改名为 Solution。
// 注意：Integer.MAX_VALUE 在 C++ 里是 INT_MAX，需要 <climits>（bits/stdc++.h 已含）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// Morris遍历求二叉树最小高度
// 测试链接 : https://leetcode.cn/problems/minimum-depth-of-binary-tree/
struct Code04_MorrisMinimumDepth {

    // 不提交这个类
    struct TreeNode {
        int val;
        TreeNode* left;
        TreeNode* right;
        TreeNode(int v = 0, TreeNode* l = nullptr, TreeNode* r = nullptr)
            : val(v), left(l), right(r) {}
    };

    // 提交如下的方法
    static int minDepth(TreeNode* head) {
        if (head == nullptr) {
            return 0;
        }
        TreeNode* cur = head;
        TreeNode* mostRight = nullptr;
        // morris遍历中，上一个节点所在的层数
        int preLevel = 0;
        // 树的右边界长度
        int rightLen;
        int ans = INT_MAX;
        while (cur != nullptr) {
            mostRight = cur->left;
            if (mostRight != nullptr) {
                rightLen = 1;
                while (mostRight->right != nullptr && mostRight->right != cur) {
                    rightLen++;
                    mostRight = mostRight->right;
                }
                if (mostRight->right == nullptr) {
                    preLevel++;
                    mostRight->right = cur;
                    cur = cur->left;
                    continue;
                } else {
                    if (mostRight->left == nullptr) {
                        ans = min(ans, preLevel);
                    }
                    preLevel -= rightLen;
                    mostRight->right = nullptr;
                }
            } else {
                preLevel++;
            }
            cur = cur->right;
        }
        // 不要忘了整棵树的最右节点
        rightLen = 1;
        cur = head;
        while (cur->right != nullptr) {
            rightLen++;
            cur = cur->right;
        }
        // 整棵树的最右节点是叶节点才纳入统计
        if (cur->left == nullptr) {
            ans = min(ans, rightLen);
        }
        return ans;
    }
};