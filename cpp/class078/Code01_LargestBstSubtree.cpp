// ============================================================
// 第 078 集【必备】树型dp-上  ·  Code01_LargestBstSubtree
// 题目：最大 BST 子树（Largest BST Subtree）
//   给定一棵二叉树，找到节点数最多的二叉搜索子树，返回该子树的节点数。
//   注意：子树必须包含其所有后代。
// 题目链接：https://leetcode.cn/problems/largest-bst-subtree/
// 原文件  ：src/class078/Code01_LargestBstSubtree.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_LargestBstSubtree.cpp -o Code01
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution（本题是会员题）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 最大BST子树
// 给定一个二叉树，找到其中最大的二叉搜索树（BST）子树，并返回该子树的大小
// 其中，最大指的是子树节点数最多的
// 二叉搜索树（BST）中的所有节点都具备以下属性：
// 左子树的值小于其父（根）节点的值
// 右子树的值大于其父（根）节点的值
// 注意：子树必须包含其所有后代
// 测试链接 : https://leetcode.cn/problems/largest-bst-subtree/

// 保留原 Java 类名
struct Code01_LargestBstSubtree {

    // 不要提交这个类
    struct TreeNode {
        int val;
        TreeNode* left;
        TreeNode* right;
        TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
    };

    // 提交如下的方法
    static int largestBSTSubtree(TreeNode* root) {
        return f(root).maxBstSize;
    }

    struct Info {
        long long max;
        long long min;
        bool isBst;
        int maxBstSize;

        Info(long long a, long long b, bool c, int d) : max(a), min(b), isBst(c), maxBstSize(d) {}
    };

    static Info f(TreeNode* x) {
        if (x == nullptr) {
            // 空树：最大值用“负无穷”、最小值用“正无穷”，保证不影响父节点的判断
            return Info(LLONG_MIN, LLONG_MAX, true, 0);
        }
        Info infol = f(x->left);
        Info infor = f(x->right);
        // 左 4信息
        // 右 4信息
        // x 整合出4信息返回
        long long max = std::max((long long)x->val, std::max(infol.max, infor.max));
        long long min = std::min((long long)x->val, std::min(infol.min, infor.min));
        bool isBst = infol.isBst && infor.isBst && infol.max < x->val && x->val < infor.min;
        int maxBSTSize;
        if (isBst) {
            maxBSTSize = infol.maxBstSize + infor.maxBstSize + 1;
        } else {
            maxBSTSize = std::max(infol.maxBstSize, infor.maxBstSize);
        }
        return Info(max, min, isBst, maxBSTSize);
    }

};

#ifndef NO_MAIN
// 本地自测：n，随后 n 行 val left right（1 基下标，0 表示空），根为 1 号点
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<Code01_LargestBstSubtree::TreeNode*> node(n + 1, nullptr);
    for (int i = 1; i <= n; i++) node[i] = new Code01_LargestBstSubtree::TreeNode();
    for (int i = 1; i <= n; i++) {
        int v, l, r;
        cin >> v >> l >> r;
        node[i]->val = v;
        if (l) node[i]->left = node[l];
        if (r) node[i]->right = node[r];
    }
    cout << Code01_LargestBstSubtree::largestBSTSubtree(n >= 1 ? node[1] : nullptr) << '\n';
    return 0;
}
#endif