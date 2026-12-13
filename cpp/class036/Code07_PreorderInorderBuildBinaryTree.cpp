// ============================================================
// 第 036 集【必备】二叉树高频题目-上-不含树型dp  ·  Code07_PreorderInorderBuildBinaryTree
// 题目：利用先序与中序遍历序列构造二叉树（LeetCode 105）
//   先序第一个是根，在中序里用哈希表 O(1) 找到根的位置 k，
//   就能切出左右子树在两段序列里的区间，递归建树。
//   元素互不相同，所以中序位置可以建 map。
// 题目链接：https://leetcode.cn/problems/construct-binary-tree-from-preorder-and-inorder-traversal/
// 原文件  ：src/class036/Code07_PreorderInorderBuildBinaryTree.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_PreorderInorderBuildBinaryTree.cpp -o Code07
// 提交 LeetCode 时把类名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code07_PreorderInorderBuildBinaryTree {

    // 不提交这个类
    struct TreeNode {
        int val;
        TreeNode *left;
        TreeNode *right;

        TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
    };

    // 提交如下的方法
    static TreeNode *buildTree(const vector<int> &pre, const vector<int> &in) {
        if (pre.size() != in.size()) {
            return nullptr;
        }
        unordered_map<int, int> map;
        for (int i = 0; i < (int)in.size(); i++) {
            map[in[i]] = i;
        }
        return f(pre, 0, (int)pre.size() - 1, in, 0, (int)in.size() - 1, map);
    }

    static TreeNode *f(const vector<int> &pre, int l1, int r1, const vector<int> &in, int l2, int r2,
                       unordered_map<int, int> &map) {
        if (l1 > r1) {
            return nullptr;
        }
        TreeNode *head = new TreeNode(pre[l1]);
        if (l1 == r1) {
            return head;
        }
        int k = map[pre[l1]];
        // pre : l1(........)[.......r1]
        // in  : (l2......)k[........r2]
        // (...)是左树对应，[...]是右树的对应
        head->left = f(pre, l1 + 1, l1 + k - l2, in, l2, k - 1, map);
        head->right = f(pre, l1 + k - l2 + 1, r1, in, k + 1, r2, map);
        return head;
    }
};

#ifndef NO_MAIN
int main() {
    using Tree = Code07_PreorderInorderBuildBinaryTree;
    vector<int> pre = {3, 9, 20, 15, 7};
    vector<int> in = {9, 3, 15, 20, 7};
    Tree::TreeNode *head = Tree::buildTree(pre, in);
    cout << head->val << " " << head->left->val << " " << head->right->val << "\n";
    return 0;
}
#endif