// ============================================================
// 第 036 集【必备】二叉树高频题目-上-不含树型dp  ·  Code02_ZigzagLevelOrderTraversal
// 题目：二叉树的锯齿形层序遍历（LeetCode 103）
//   第 1 层从左往右、第 2 层从右往左、交替进行，返回 vector<vector<int>>。
// 题目链接：https://leetcode.cn/problems/binary-tree-zigzag-level-order-traversal/
// 原文件  ：src/class036/Code02_ZigzagLevelOrderTraversal.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_ZigzagLevelOrderTraversal.cpp -o Code02
// 提交 LeetCode 时把类名改成 Solution，把 zigzagLevelOrder 改名为 zigzagLevelOrder。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_ZigzagLevelOrderTraversal {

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
    static const int MAXN = 2001;

    inline static TreeNode *queue[MAXN];

    inline static int l, r;

    static vector<vector<int>> zigzagLevelOrder(TreeNode *root) {
        vector<vector<int>> ans;
        if (root != nullptr) {
            l = r = 0;
            queue[r++] = root;
            // false 代表从左往右
            // true 代表从右往左
            bool reverse = false;
            while (l < r) {
                int size = r - l;
                vector<int> list;
                // reverse == false, 左 -> 右， l....r-1, 收集size个
                // reverse == true,  右 -> 左， r-1....l, 收集size个
                // 左 -> 右, i = i + 1
                // 右 -> 左, i = i - 1
                for (int i = reverse ? r - 1 : l, j = reverse ? -1 : 1, k = 0; k < size; i += j, k++) {
                    TreeNode *cur = queue[i];
                    list.push_back(cur->val);
                }
                for (int i = 0; i < size; i++) {
                    TreeNode *cur = queue[l++];
                    if (cur->left != nullptr) {
                        queue[r++] = cur->left;
                    }
                    if (cur->right != nullptr) {
                        queue[r++] = cur->right;
                    }
                }
                ans.push_back(list);
                reverse = !reverse;
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    using Tree = Code02_ZigzagLevelOrderTraversal;
    Tree::TreeNode *head = new Tree::TreeNode(3);
    head->left = new Tree::TreeNode(9);
    head->right = new Tree::TreeNode(20);
    head->right->left = new Tree::TreeNode(15);
    head->right->right = new Tree::TreeNode(7);

    vector<vector<int>> a = Tree::zigzagLevelOrder(head);
    for (auto &row : a) {
        for (int x : row) {
            cout << x << " ";
        }
        cout << "\n";
    }
    return 0;
}
#endif