// ============================================================
// 第 036 集【必备】二叉树高频题目-上-不含树型dp  ·  Code01_LevelOrderTraversal
// 题目：二叉树的层序遍历（LeetCode 102）
//   按层从左到右收集节点值，返回 vector<vector<int>>。
//   两个版本：levelOrder1 是「节点进队时记录层号」的普通 bfs；
//   levelOrder2 是「一次处理一层」的优化 bfs（推荐）。
// 题目链接：https://leetcode.cn/problems/binary-tree-level-order-traversal/
// 原文件  ：src/class036/Code01_LevelOrderTraversal.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_LevelOrderTraversal.cpp -o Code01
// 提交 LeetCode 时把类名改成 Solution，把 levelOrder2 改名为 levelOrder。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_LevelOrderTraversal {

    // 不提交这个类
    struct TreeNode {
        int val;
        TreeNode *left;
        TreeNode *right;

        // 原 java 的字段默认是 null，C++ 指针不会自动置空
        TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
    };

    // 提交时把方法名改为levelOrder，此方法为普通bfs，此题不推荐
    static vector<vector<int>> levelOrder1(TreeNode *root) {
        vector<vector<int>> ans;
        if (root != nullptr) {
            // 注意：类里有个同名静态数组成员 queue，这里必须写 std::queue 才能取到标准容器
            std::queue<TreeNode *> queue;
            unordered_map<TreeNode *, int> levels;
            queue.push(root);
            levels[root] = 0;
            while (!queue.empty()) {
                TreeNode *cur = queue.front();
                queue.pop();
                int level = levels[cur];
                if ((int)ans.size() == level) {
                    ans.push_back(vector<int>());
                }
                ans[level].push_back(cur->val);
                if (cur->left != nullptr) {
                    queue.push(cur->left);
                    levels[cur->left] = level + 1;
                }
                if (cur->right != nullptr) {
                    queue.push(cur->right);
                    levels[cur->right] = level + 1;
                }
            }
        }
        return ans;
    }

    // 如果测试数据量变大了就修改这个值
    static const int MAXN = 2001;

    inline static TreeNode *queue[MAXN];

    inline static int l, r;

    // 提交时把方法名改为levelOrder，此方法为每次处理一层的优化bfs，此题推荐
    static vector<vector<int>> levelOrder2(TreeNode *root) {
        vector<vector<int>> ans;
        if (root != nullptr) {
            l = r = 0;
            queue[r++] = root;
            while (l < r) { // 队列里还有东西
                int size = r - l;
                vector<int> list;
                for (int i = 0; i < size; i++) {
                    TreeNode *cur = queue[l++];
                    list.push_back(cur->val);
                    if (cur->left != nullptr) {
                        queue[r++] = cur->left;
                    }
                    if (cur->right != nullptr) {
                        queue[r++] = cur->right;
                    }
                }
                ans.push_back(list);
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    using Tree = Code01_LevelOrderTraversal;
    Tree::TreeNode *head = new Tree::TreeNode(3);
    head->left = new Tree::TreeNode(9);
    head->right = new Tree::TreeNode(20);
    head->right->left = new Tree::TreeNode(15);
    head->right->right = new Tree::TreeNode(7);

    vector<vector<int>> a = Tree::levelOrder2(head);
    for (auto &row : a) {
        for (int x : row) {
            cout << x << " ";
        }
        cout << "\n";
    }
    return 0;
}
#endif