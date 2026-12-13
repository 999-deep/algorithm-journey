// ============================================================
// 第 078 集【必备】树型dp-上  ·  Code04_DistributeCoins
// 题目：在二叉树中分配硬币
//   每个节点有 val 枚硬币，全树共 n 枚；每次把一枚硬币沿边移动一格，
//   求让每个节点恰好 1 枚硬币的最少移动次数。
// 题目链接：https://leetcode.cn/problems/distribute-coins-in-binary-tree/
// 原文件  ：src/class078/Code04_DistributeCoins.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_DistributeCoins.cpp -o Code04
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 在二叉树中分配硬币
// 给你一个有 n 个结点的二叉树的根结点 root
// 其中树中每个结点 node 都对应有 node.val 枚硬币
// 整棵树上一共有 n 枚硬币
// 在一次移动中，我们可以选择两个相邻的结点，然后将一枚硬币从其中一个结点移动到另一个结点
// 移动可以是从父结点到子结点，或者从子结点移动到父结点
// 返回使每个结点上 只有 一枚硬币所需的 最少 移动次数
// 测试链接 : https://leetcode.cn/problems/distribute-coins-in-binary-tree/

// 保留原 Java 类名
struct Code04_DistributeCoins {

    // 不要提交这个类
    struct TreeNode {
        int val;
        TreeNode* left;
        TreeNode* right;
        TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
    };

    // 提交如下的方法
    static int distributeCoins(TreeNode* root) {
        return f(root).move;
    }

    struct Info {
        int cnt;
        int sum;
        int move;

        Info(int a, int b, int c) : cnt(a), sum(b), move(c) {}
    };

    static Info f(TreeNode* x) {
        if (x == nullptr) {
            return Info(0, 0, 0);
        }
        Info infol = f(x->left);
        Info infor = f(x->right);
        int cnts = infol.cnt + infor.cnt + 1;
        int sums = infol.sum + infor.sum + x->val;
        int moves = infol.move + infor.move + abs(infol.cnt - infol.sum) + abs(infor.cnt - infor.sum);
        return Info(cnts, sums, moves);
    }

};

#ifndef NO_MAIN
// 本地自测：n，随后 n 行 val left right（1 基下标，0 表示空），根为 1 号点
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<Code04_DistributeCoins::TreeNode*> node(n + 1, nullptr);
    for (int i = 1; i <= n; i++) node[i] = new Code04_DistributeCoins::TreeNode();
    for (int i = 1; i <= n; i++) {
        int v, l, r;
        cin >> v >> l >> r;
        node[i]->val = v;
        if (l) node[i]->left = node[l];
        if (r) node[i]->right = node[r];
    }
    cout << Code04_DistributeCoins::distributeCoins(n >= 1 ? node[1] : nullptr) << '\n';
    return 0;
}
#endif