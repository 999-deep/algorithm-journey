// ============================================================
// 第 078 集【必备】树型dp-上  ·  Code07_PathSumIII
// 题目：路径总和 III
//   统计节点值之和等于 targetSum 的向下路径条数（起止点任意）。
// 题目链接：https://leetcode.cn/problems/path-sum-iii/
// 原文件  ：src/class078/Code07_PathSumIII.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_PathSumIII.cpp -o Code07
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 路径总和 III
// 给定一个二叉树的根节点 root ，和一个整数 targetSum
// 求该二叉树里节点值之和等于 targetSum 的 路径 的数目
// 路径 不需要从根节点开始，也不需要在叶子节点结束
// 但是路径方向必须是向下的（只能从父节点到子节点）
// 测试链接 : https://leetcode.cn/problems/path-sum-iii/

// 保留原 Java 类名
struct Code07_PathSumIII {

    // 不要提交这个类
    struct TreeNode {
        int val;
        TreeNode* left;
        TreeNode* right;
        TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
    };

    // 提交如下的方法
    static int pathSum(TreeNode* root, int sum) {
        unordered_map<long long, int> presum;
        presum[0L] = 1;
        ans = 0;
        f(root, sum, 0, presum);
        return ans;
    }

    inline static int ans = 0;

    // sum : 从头节点出发，来到x的时候，上方累加和是多少
    // 路径必须以x作为结尾，路径累加和是target的路径数量，累加到全局变量ans上
    static void f(TreeNode* x, int target, long long sum, unordered_map<long long, int>& presum) {
        if (x != nullptr) {
            sum += x->val; // 从头节点出发一路走到x的整体累加和
            ans += presum.count(sum - target) ? presum[sum - target] : 0;
            presum[sum] = (presum.count(sum) ? presum[sum] : 0) + 1;
            f(x->left, target, sum, presum);
            f(x->right, target, sum, presum);
            presum[sum] = presum[sum] - 1;
        }
    }

};

#ifndef NO_MAIN
// 本地自测：n target，随后 n 行 val left right（1 基下标，0 表示空），根为 1 号点
int main() {
    int n, target;
    if (!(cin >> n >> target)) return 0;
    vector<Code07_PathSumIII::TreeNode*> node(n + 1, nullptr);
    for (int i = 1; i <= n; i++) node[i] = new Code07_PathSumIII::TreeNode();
    for (int i = 1; i <= n; i++) {
        int v, l, r;
        cin >> v >> l >> r;
        node[i]->val = v;
        if (l) node[i]->left = node[l];
        if (r) node[i]->right = node[r];
    }
    cout << Code07_PathSumIII::pathSum(n >= 1 ? node[1] : nullptr, target) << '\n';
    return 0;
}
#endif