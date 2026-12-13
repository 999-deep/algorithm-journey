// ============================================================
// 第 036 集【必备】二叉树高频题目-上-不含树型dp  ·  Code04_DepthOfBinaryTree
// 题目：求二叉树的最大、最小深度（LeetCode 104 / 111）
//   最大深度 = 根到最远叶子的节点数；最小深度 = 根到最近叶子的节点数。
//   注意最小深度必须走到「叶子」才算，只有一个孩子的节点不能按空孩子算 1。
// 题目链接：https://leetcode.cn/problems/maximum-depth-of-binary-tree/
//           https://leetcode.cn/problems/minimum-depth-of-binary-tree/
// 原文件  ：src/class036/Code04_DepthOfBinaryTree.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_DepthOfBinaryTree.cpp -o Code04
// 提交 LeetCode 时把类名改成 Solution（两道题各提交对应方法）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_DepthOfBinaryTree {

    // 不提交这个类
    struct TreeNode {
        int val;
        TreeNode *left;
        TreeNode *right;

        TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
    };

    // 测试链接 : https://leetcode.cn/problems/maximum-depth-of-binary-tree/
    static int maxDepth(TreeNode *root) {
        return root == nullptr ? 0 : max(maxDepth(root->left), maxDepth(root->right)) + 1;
    }

    // 测试链接 : https://leetcode.cn/problems/minimum-depth-of-binary-tree/
    // 原 java 这里是实例方法（非 static），C++ 同样保留为非静态成员函数
    int minDepth(TreeNode *root) {
        if (root == nullptr) {
            // 当前的树是空树
            return 0;
        }
        if (root->left == nullptr && root->right == nullptr) {
            // 当前root是叶节点
            return 1;
        }
        int ldeep = INT_MAX;
        int rdeep = INT_MAX;
        if (root->left != nullptr) {
            ldeep = minDepth(root->left);
        }
        if (root->right != nullptr) {
            rdeep = minDepth(root->right);
        }
        return min(ldeep, rdeep) + 1;
    }
};

#ifndef NO_MAIN
int main() {
    using Tree = Code04_DepthOfBinaryTree;
    Tree::TreeNode *head = new Tree::TreeNode(3);
    head->left = new Tree::TreeNode(9);
    head->right = new Tree::TreeNode(20);
    head->right->left = new Tree::TreeNode(15);
    head->right->right = new Tree::TreeNode(7);

    Tree obj;
    cout << Tree::maxDepth(head) << "\n"; // 3
    cout << obj.minDepth(head) << "\n";   // 2
    return 0;
}
#endif