// ============================================================
// 第 078 集【必备】树型dp-上  ·  Code06_BinaryTreeCameras
// 题目：监控二叉树
//   在节点上放摄像头，可监控父、自身、直接子节点，求覆盖全部节点的最少摄像头数。
// 题目链接：https://leetcode.cn/problems/binary-tree-cameras/
// 原文件  ：src/class078/Code06_BinaryTreeCameras.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_BinaryTreeCameras.cpp -o Code06
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution（原方法是实例方法，保留）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 监控二叉树
// 给定一个二叉树，我们在树的节点上安装摄像头
// 节点上的每个摄影头都可以监视其父对象、自身及其直接子对象
// 计算监控树的所有节点所需的最小摄像头数量
// 测试链接 : https://leetcode.cn/problems/binary-tree-cameras/

// 保留原 Java 类名
struct Code06_BinaryTreeCameras {

    // 不要提交这个类
    struct TreeNode {
        int val;
        TreeNode* left;
        TreeNode* right;
        TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
    };

    // 提交如下的方法
    int minCameraCover(TreeNode* root) {
        ans = 0;
        if (f(root) == 0) {
            ans++;
        }
        return ans;
    }

    // 遍历过程中一旦需要放置相机，ans++
    inline static int ans = 0;

    // 递归含义
    // 假设x上方一定有父亲的情况下，这个假设很重要
    // x为头的整棵树，最终想都覆盖，
    // 并且想使用最少的摄像头，x应该是什么样的状态
    // 返回值含义
    // 0: x是无覆盖的状态，x下方的节点都已经被覆盖
    // 1: x是覆盖状态，x上没摄像头，x下方的节点都已经被覆盖
    // 2: x是覆盖状态，x上有摄像头，x下方的节点都已经被覆盖
    int f(TreeNode* x) {
        if (x == nullptr) {
            return 1;
        }
        int left = f(x->left);
        int right = f(x->right);
        if (left == 0 || right == 0) {
            ans++;
            return 2;
        }
        if (left == 1 && right == 1) {
            return 0;
        }
        return 1;
    }

};

#ifndef NO_MAIN
// 本地自测：n，随后 n 行 val left right（1 基下标，0 表示空），根为 1 号点
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<Code06_BinaryTreeCameras::TreeNode*> node(n + 1, nullptr);
    for (int i = 1; i <= n; i++) node[i] = new Code06_BinaryTreeCameras::TreeNode();
    for (int i = 1; i <= n; i++) {
        int v, l, r;
        cin >> v >> l >> r;
        node[i]->val = v;
        if (l) node[i]->left = node[l];
        if (r) node[i]->right = node[r];
    }
    Code06_BinaryTreeCameras solver;
    cout << solver.minCameraCover(n >= 1 ? node[1] : nullptr) << '\n';
    return 0;
}
#endif