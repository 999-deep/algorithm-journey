// ============================================================
// 第 124 集【扩展】Morris遍历  ·  Code01_MorrisPreorderInorder
// 题目：二叉树的前序遍历 / 中序遍历（LeetCode 144 / 94）
//   Morris 遍历：利用叶子节点的空右指针回到祖先，做到 O(1) 额外空间
//   完成先序、中序、后序三种遍历。
// 题目链接：https://leetcode.cn/problems/binary-tree-preorder-traversal/
//           https://leetcode.cn/problems/binary-tree-inorder-traversal/
// 原文件  ：src/class124/Code01_MorrisPreorderInorder.java
// 编译    ：g++ -std=c++17 -O2 -Wall -c Code01_MorrisPreorderInorder.cpp
//           （LeetCode 模式，无 main，用 -c 只做编译检查）
//
// 提交 LeetCode 时把 struct Code01_MorrisPreorderInorder 改名为 Solution。
// 原 java 里 TreeNode 是本类的内部类，这里同样做成嵌套结构体，
// 这样 tests.cpp 同时 include 本集多个 cpp 时不会出现 TreeNode 重定义。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// Morris遍历实现先序和中序遍历
// 测试链接 : https://leetcode.cn/problems/binary-tree-preorder-traversal/
// 测试链接 : https://leetcode.cn/problems/binary-tree-inorder-traversal/
struct Code01_MorrisPreorderInorder {

    // 不提交这个类
    struct TreeNode {
        int val;
        TreeNode* left;
        TreeNode* right;
        TreeNode(int v = 0, TreeNode* l = nullptr, TreeNode* r = nullptr)
            : val(v), left(l), right(r) {}
    };

    // Morris遍历
    static void morris(TreeNode* head) {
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
                }
            }
            cur = cur->right;
        }
    }

    // Morris遍历实现先序遍历
    // 测试链接 : https://leetcode.cn/problems/binary-tree-preorder-traversal/
    // 提交preorderTraversal方法，可以直接通过
    static vector<int> preorderTraversal(TreeNode* head) {
        vector<int> ans;
        morrisPreorder(head, ans);
        return ans;
    }

    static void morrisPreorder(TreeNode* head, vector<int>& ans) {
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
                    ans.push_back(cur->val);
                    mostRight->right = cur;
                    cur = cur->left;
                    continue;
                } else { // 第二次到达
                    mostRight->right = nullptr;
                }
            } else { // cur无左树
                ans.push_back(cur->val);
            }
            cur = cur->right;
        }
    }

    // Morris遍历实现中序遍历
    // 测试链接 : https://leetcode.cn/problems/binary-tree-inorder-traversal/
    // 提交inorderTraversal方法，可以直接通过
    static vector<int> inorderTraversal(TreeNode* head) {
        vector<int> ans;
        morrisInorder(head, ans);
        return ans;
    }

    static void morrisInorder(TreeNode* head, vector<int>& ans) {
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
                }
            }
            ans.push_back(cur->val);
            cur = cur->right;
        }
    }
};