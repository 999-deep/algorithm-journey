// ============================================================
// 第 078 集【必备】树型dp-上  ·  Code02_MaximumSumBst
// 题目：二叉搜索子树的最大键值和
//   返回任意二叉搜索子树的最大键值和（空树算 0）。
// 题目链接：https://leetcode.cn/problems/maximum-sum-bst-in-binary-tree/
// 原文件  ：src/class078/Code02_MaximumSumBst.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_MaximumSumBst.cpp -o Code02
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 二叉搜索子树的最大键值和
// 给你一棵以 root 为根的二叉树
// 请你返回 任意 二叉搜索子树的最大键值和
// 二叉搜索树的定义如下：
// 任意节点的左子树中的键值都 小于 此节点的键值
// 任意节点的右子树中的键值都 大于 此节点的键值
// 任意节点的左子树和右子树都是二叉搜索树
// 测试链接 : https://leetcode.cn/problems/maximum-sum-bst-in-binary-tree/

// 保留原 Java 类名
struct Code02_MaximumSumBst {

    // 不要提交这个类
    struct TreeNode {
        int val;
        TreeNode* left;
        TreeNode* right;
        TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
    };

    // 提交如下的方法
    static int maxSumBST(TreeNode* root) {
        return f(root).maxBstSum;
    }

    struct Info {
        // 为什么这里的max和min是int类型？
        // 因为题目的数据量规定，
        // 节点值在[-4 * 10^4，4 * 10^4]范围
        // 所以int类型的最小值和最大值就够用了
        // 不需要用long类型
        int max;
        int min;
        int sum;
        bool isBst;
        int maxBstSum;

        Info(int a, int b, int c, bool d, int e) : max(a), min(b), sum(c), isBst(d), maxBstSum(e) {}
    };

    static Info f(TreeNode* x) {
        if (x == nullptr) {
            return Info(INT_MIN, INT_MAX, 0, true, 0);
        }
        Info infol = f(x->left);
        Info infor = f(x->right);
        int max = std::max(x->val, std::max(infol.max, infor.max));
        int min = std::min(x->val, std::min(infol.min, infor.min));
        int sum = infol.sum + infor.sum + x->val;
        bool isBst = infol.isBst && infor.isBst && infol.max < x->val && x->val < infor.min;
        int maxBstSum = std::max(infol.maxBstSum, infor.maxBstSum);
        if (isBst) {
            maxBstSum = std::max(maxBstSum, sum);
        }
        return Info(max, min, sum, isBst, maxBstSum);
    }

};

#ifndef NO_MAIN
// 本地自测：n，随后 n 行 val left right（1 基下标，0 表示空），根为 1 号点
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<Code02_MaximumSumBst::TreeNode*> node(n + 1, nullptr);
    for (int i = 1; i <= n; i++) node[i] = new Code02_MaximumSumBst::TreeNode();
    for (int i = 1; i <= n; i++) {
        int v, l, r;
        cin >> v >> l >> r;
        node[i]->val = v;
        if (l) node[i]->left = node[l];
        if (r) node[i]->right = node[r];
    }
    cout << Code02_MaximumSumBst::maxSumBST(n >= 1 ? node[1] : nullptr) << '\n';
    return 0;
}
#endif