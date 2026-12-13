// ============================================================
// 第 078 集【必备】树型dp-上  ·  Code01_LargestBstSubtreeNowcoder
// 题目：最大 BST 子树（牛客版，带建树输入）
//   与 Code01 同一算法，按牛客格式读入「n 个点、每个点的左右儿子」建树后求答案。
// 题目链接：https://www.nowcoder.com/practice/380d49d7f99242709ab4b91c36bf2acc
// 原文件  ：src/class078/Code01_LargestBstSubtreeNowcoder.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_LargestBstSubtreeNowcoder.cpp -o Code01N
// 说明    ：ACM 模式，提交时把 struct 名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 最大BST子树，牛客测试
// 因为题目1是leetcode收费题，所以补充一个牛客的测试链接
// 题意完全一样，但是需要根据牛客给的数据格式，建立二叉树
// 测试链接 : https://www.nowcoder.com/practice/380d49d7f99242709ab4b91c36bf2acc
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 保留原 Java 类名
struct Code01_LargestBstSubtreeNowcoder {

    struct TreeNode {
        int val;
        TreeNode* left;
        TreeNode* right;

        TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
    };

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
            return Info(LLONG_MIN, LLONG_MAX, true, 0);
        }
        Info infol = f(x->left);
        Info infor = f(x->right);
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
// 根据牛客的题目描述，读入数据、建二叉树、调用方法、打印答案
// 输入：n root，随后 n 行 fa left right（点为 1..n，点权就是编号，0 表示空）
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, root;
    if (!(cin >> n >> root)) return 0;
    vector<Code01_LargestBstSubtreeNowcoder::TreeNode*> arr(n + 1, nullptr);
    for (int i = 1; i <= n; i++) {
        arr[i] = new Code01_LargestBstSubtreeNowcoder::TreeNode(i);
    }
    for (int i = 1, fa, l, r; i <= n; i++) {
        cin >> fa >> l >> r;
        if (l != 0) {
            arr[fa]->left = arr[l];
        }
        if (r != 0) {
            arr[fa]->right = arr[r];
        }
    }
    cout << Code01_LargestBstSubtreeNowcoder::largestBSTSubtree(arr[root]) << '\n';
    return 0;
}
#endif