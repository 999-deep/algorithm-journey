// ============================================================
// 第 036 集【必备】二叉树高频题目-上-不含树型dp  ·  Code03_WidthOfBinaryTree1
// 题目：二叉树的最大特殊宽度（LeetCode 662）
//   把树按完全二叉树的编号方式给每个节点编号（根 1，左 2i，右 2i+1），
//   每一层的宽度 = 该层最右编号 - 最左编号 + 1，求所有层的最大宽度。
//   空节点也占编号，所以编号用 long 存（链状树会指数增长）。
// 题目链接：https://leetcode.cn/problems/maximum-width-of-binary-tree/
// 原文件  ：src/class036/Code03_WidthOfBinaryTree1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_WidthOfBinaryTree1.cpp -o Code03_1
// 提交 LeetCode 时把类名改成 Solution，把 widthOfBinaryTree 改名为 widthOfBinaryTree。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_WidthOfBinaryTree1 {

    // 不提交这个类
    struct TreeNode {
        int val;
        TreeNode *left;
        TreeNode *right;

        TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
    };

    // 提交以下的方法
    // 用每次处理一层的优化bfs就非常容易实现
    // 如果测试数据量变大了就修改这个值
    static const int MAXN = 3001;

    inline static TreeNode *nq[MAXN];

    inline static long long iq[MAXN];

    inline static int l, r;

    static int widthOfBinaryTree(TreeNode *root) {
        if (root == nullptr) {
            return 0; // 原 java 直接解引用 root，空树会崩；这里补一个空树判断
        }
        int ans = 1;
        l = r = 0;
        nq[r] = root;
        iq[r++] = 1;
        while (l < r) {
            int size = r - l;
            ans = max(ans, (int)(iq[r - 1] - iq[l] + 1));
            for (int i = 0; i < size; i++) {
                TreeNode *node = nq[l];
                long long id = iq[l++];
                if (node->left != nullptr) {
                    nq[r] = node->left;
                    iq[r++] = id * 2;
                }
                if (node->right != nullptr) {
                    nq[r] = node->right;
                    iq[r++] = id * 2 + 1;
                }
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    using Tree = Code03_WidthOfBinaryTree1;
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