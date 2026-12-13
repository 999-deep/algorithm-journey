// ============================================================
// 第 037 集【必备】二叉树高频题目-下-不含树型dp  ·  Code05_ValidateBinarySearchTree
// 题目：验证二叉搜索树
//   判断一棵树是不是搜索二叉树（中序严格递增 / 递归汇总子树 min-max）。
// 题目链接：https://leetcode.cn/problems/validate-binary-search-tree/
// 原文件  ：src/class037/Code05_ValidateBinarySearchTree.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_ValidateBinarySearchTree.cpp -o Code05
// 说明    ：LeetCode 模式。提交时把外层类名改成 Solution，
//           两个方法提交时任选一个改名为 isValidBST。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_ValidateBinarySearchTree {

    // 不提交这个类
    struct TreeNode {
        int val;
        TreeNode* left;
        TreeNode* right;
        TreeNode() : val(0), left(nullptr), right(nullptr) {}
        TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
    };

    // 提交以下的方法
    static const int MAXN = 10001;

    inline static TreeNode* stack[10001];

    inline static int r = 0;

    // 提交时改名为isValidBST
    // 版本一：非递归中序遍历，用一个 pre 记住上一个弹出的节点
    static bool isValidBST1(TreeNode* head) {
        if (head == nullptr) {
            return true;
        }
        TreeNode* pre = nullptr;
        r = 0;
        while (r > 0 || head != nullptr) {
            if (head != nullptr) {
                stack[r++] = head;
                head = head->left;
            } else {
                head = stack[--r];
                if (pre != nullptr && pre->val >= head->val) {
                    return false;
                }
                pre = head;
                head = head->right;
            }
        }
        return true;
    }

    // 原 java 是 public static long min, max;
    // C++ 的 long 在 Windows/MinGW 上是 32 位，这里必须用 long long 才对得上 Java 的 64 位 long。
    inline static long long min = LLONG_MAX;
    inline static long long max = LLONG_MIN;

    // 提交时改名为isValidBST
    // 版本二：递归，返回时把子树的 min/max 汇总到全局变量里
    static bool isValidBST2(TreeNode* head) {
        if (head == nullptr) {
            min = LLONG_MAX;
            max = LLONG_MIN;
            return true;
        }
        bool lok = isValidBST2(head->left);
        long long lmin = min;
        long long lmax = max;
        bool rok = isValidBST2(head->right);
        long long rmin = min;
        long long rmax = max;
        min = std::min(std::min(lmin, rmin), (long long)head->val);
        max = std::max(std::max(lmax, rmax), (long long)head->val);
        return lok && rok && lmax < head->val && head->val < rmin;
    }
};

#ifndef NO_MAIN
// 原 java 是 LeetCode 方法，没有 main。这里做一个最小演示。
int main() {
    using T = Code05_ValidateBinarySearchTree::TreeNode;
    T* root = new T(2);
    root->left = new T(1);
    root->right = new T(3);
    cout << (Code05_ValidateBinarySearchTree::isValidBST1(root) ? "true" : "false") << '\n';   // true
    cout << (Code05_ValidateBinarySearchTree::isValidBST2(root) ? "true" : "false") << '\n';   // true
    return 0;
}
#endif