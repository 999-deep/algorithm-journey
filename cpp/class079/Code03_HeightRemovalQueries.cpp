// ============================================================
// 079【必备】树型dp-下  ·  Code03_HeightRemovalQueries
// 题目：移除子树后的二叉树高度
//   二叉树节点值为 1..n 且互不相同；对每次查询，删掉以 queries[i] 为根的整棵子树
//   求删完后树的高度（边数）。查询之间互相独立
// 题目链接：https://leetcode.cn/problems/height-of-binary-tree-after-subtree-removal-queries/
// 原文件  ：src/class079/Code03_HeightRemovalQueries.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_HeightRemovalQueries.cpp -o Code03
// 提交 LeetCode 时把类名 Code03_HeightRemovalQueries 改成 Solution
// 说明    ：链状树最深可达 n = 1e5 层，f 是递归的，本地跑深链请给足栈
//           （g++ 加 -Wl,--stack=268435456）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code03_HeightRemovalQueries {

    // 不要提交这个类
    struct TreeNode {
        int val;
        TreeNode* left;
        TreeNode* right;
        TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
    };

    // 提交如下的方法
    static const int MAXN = 100010;

    // 下标为节点的值
    inline static int dfn[MAXN];

    // 下标为dfn序号
    inline static int deep[MAXN];

    // 下标为dfn序号
    inline static int size[MAXN];

    inline static int maxl[MAXN];

    inline static int maxr[MAXN];

    inline static int dfnCnt;

    static vector<int> treeQueries(TreeNode* root, vector<int>& queries) {
        dfnCnt = 0;
        // 原版没有空树保护；LeetCode 保证 queries 非空且 queries[i] != 根值，
        // 这里加一行只为了让本地测试能传空树，不改变原语义
        if (root == nullptr) {
            return vector<int>(queries.size(), 0);
        }
        f(root, 0);
        for (int i = 1; i <= dfnCnt; i++) {
            maxl[i] = max(maxl[i - 1], deep[i]);
        }
        maxr[dfnCnt + 1] = 0;
        for (int i = dfnCnt; i >= 1; i--) {
            maxr[i] = max(maxr[i + 1], deep[i]);
        }
        int m = (int)queries.size();
        vector<int> ans(m);
        for (int i = 0; i < m; i++) {
            int leftMax = maxl[dfn[queries[i]] - 1];
            int rightMax = maxr[dfn[queries[i]] + size[dfn[queries[i]]]];
            ans[i] = max(leftMax, rightMax);
        }
        return ans;
    }

    // 来到x节点，从头节点到x节点经过了k条边
    static void f(TreeNode* x, int k) {
        int i = ++dfnCnt;
        dfn[x->val] = i;
        deep[i] = k;
        size[i] = 1;
        if (x->left != nullptr) {
            f(x->left, k + 1);
            size[i] += size[dfn[x->left->val]];
        }
        if (x->right != nullptr) {
            f(x->right, k + 1);
            size[i] += size[dfn[x->right->val]];
        }
    }
};

#ifndef NO_MAIN
// 输入：n，随后按 val = 1..n 的顺序给 n 行 val left right
//       （左右孩子用它们的 val 表示，-1 表示空），再一行 m，随后 m 个查询值
int main() {
    int n;
    while (scanf("%d", &n) == 1) {
        vector<Code03_HeightRemovalQueries::TreeNode> pool(n);
        for (int i = 0; i < n; i++) {
            int val, l, r;
            scanf("%d %d %d", &val, &l, &r);
            pool[i].val = val;
            pool[i].left = nullptr;
            pool[i].right = nullptr;
            if (l != -1) pool[i].left = &pool[l - 1];
            if (r != -1) pool[i].right = &pool[r - 1];
        }
        int m;
        scanf("%d", &m);
        vector<int> queries(m);
        for (int i = 0; i < m; i++) {
            scanf("%d", &queries[i]);
        }
        vector<int> ans = Code03_HeightRemovalQueries::treeQueries(&pool[0], queries);
        for (int i = 0; i < (int)ans.size(); i++) {
            printf("%d%c", ans[i], i + 1 == (int)ans.size() ? '\n' : ' ');
        }
    }
    return 0;
}
#endif