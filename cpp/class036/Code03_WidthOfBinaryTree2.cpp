// ============================================================
// 第 036 集【必备】二叉树高频题目-上-不含树型dp  ·  Code03_WidthOfBinaryTree2
// 题目：二叉树的最大特殊宽度（LeetCode 662）—— 同一题的 C++ 版对照实现
//   原 java 文件里整段都是注释掉的 C++ 解法（作者给 C++ 版留的备份）：
//   「如下实现是C++的版本，C++版本和java版本逻辑完全一样」。
//   本文件把那段注释保留在下方，并按它在 struct 里给出可直接编译的等价实现。
// 题目链接：https://leetcode.cn/problems/maximum-width-of-binary-tree/
// 原文件  ：src/class036/Code03_WidthOfBinaryTree2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_WidthOfBinaryTree2.cpp -o Code03_2
// 提交 LeetCode 时把类名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// ---- 原 java 文件里的注释内容，原样保留 ----
//using ULL = unsigned long long;
//
//class Solution {
//public:
//   static const int MAXN = 3001;
//   TreeNode* nq[MAXN];
//   ULL iq[MAXN];
//   int l, r;
//
//   int widthOfBinaryTree(TreeNode* root) {
//       int ans = 1;
//       l = r = 0;
//       nq[r] = root;
//       iq[r++] = 1ULL;
//       while (l < r) {
//           int size = r - l;
//           ans = std::max(ans, (int)(iq[r - 1] - iq[l] + 1));
//           for (int i = 0; i < size; i++) {
//               TreeNode* node = nq[l];
//               ULL id = iq[l++];
//               if (node->left != nullptr) {
//                   nq[r] = node->left;
//                   iq[r++] = id * 2ULL;
//               }
//               if (node->right != nullptr) {
//                   nq[r] = node->right;
//                   iq[r++] = id * 2ULL + 1ULL;
//               }
//           }
//       }
//       return ans;
//   }
//};
// ---- 注释内容结束 ----

// 保留原 Java 类名（原 java 是注释里的 class Solution，这里按规范用原名 struct）
struct Code03_WidthOfBinaryTree2 {

    struct TreeNode {
        int val;
        TreeNode *left;
        TreeNode *right;

        TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
    };

    using ULL = unsigned long long;

    static const int MAXN = 3001;

    inline static TreeNode *nq[MAXN];
    inline static ULL iq[MAXN];
    inline static int l, r;

    static int widthOfBinaryTree(TreeNode *root) {
        if (root == nullptr) {
            return 0; // 空树保护，原注释版没有这一步
        }
        int ans = 1;
        l = r = 0;
        nq[r] = root;
        iq[r++] = 1ULL;
        while (l < r) {
            int size = r - l;
            ans = max(ans, (int)(iq[r - 1] - iq[l] + 1));
            for (int i = 0; i < size; i++) {
                TreeNode *node = nq[l];
                ULL id = iq[l++];
                if (node->left != nullptr) {
                    nq[r] = node->left;
                    iq[r++] = id * 2ULL;
                }
                if (node->right != nullptr) {
                    nq[r] = node->right;
                    iq[r++] = id * 2ULL + 1ULL;
                }
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    using Tree = Code03_WidthOfBinaryTree2;
    Tree::TreeNode *head = new Tree::TreeNode(1);
    head->left = new Tree::TreeNode(3);
    head->right = new Tree::TreeNode(2);
    head->left->left = new Tree::TreeNode(5);
    head->left->right = new Tree::TreeNode(3);
    head->right->right = new Tree::TreeNode(9);
    cout << Tree::widthOfBinaryTree(head) << "\n"; // 4
    return 0;
}
#endif