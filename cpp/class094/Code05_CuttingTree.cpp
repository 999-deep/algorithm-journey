// ============================================================
// 第 094 集【必备】贪心经典题目专题6  ·  Code05_CuttingTree
// 题目：砍树
//   n 棵树，每棵树给出「第一天的初始重量」和「每天的增长重量」；
//   每天最多砍 1 棵树，砍下时收益 = 初始重量 + 增长重量 * (已经过的天数)；
//   从第 1 天开始一共 m 天，返回 m 天内能获得的最大收益。
// 题目链接：https://pintia.cn/problem-sets/91827364500/exam/problems/type/7?problemSetProblemId=91827367873
// 原文件  ：src/class094/Code05_CuttingTree.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_CuttingTree.cpp -o Code05
// ============================================================
// 【提交格式】ACM 模式（原 Java 用 StreamTokenizer 读输入），
//   提交时把类名 Code05_CuttingTree 改成 "Main" 即可直接通过。
// 【说明】这个题现在收费了，验证很困难，原 Java 作者找了一个平替题目，
//   就是本集 Code06_CookingPlan，贪心思路非常类似。
// 【思路】初始重量和砍伐顺序无关（砍哪棵都拿到固定的初始量），
//   但增长量越大的树越该晚砍，所以按「每天增长量」升序排序。
//   排序后就是 01 背包（讲解 073）：dp[i][j] 表示前 i 棵树里选若干棵、
//   用 j 天砍完的最大收益；第 i 棵若不砍是 dp[i-1][j]，
//   若砍则它是第 j 天砍的（前面的 j-1 天砍了别的），收益加
//   tree[i][0] + tree[i][1] * (j - 1)。
// 【C++ 移植要点】Java 的 int[][] tree 排序要用 Arrays.sort(区间, 比较器)，
//   C++ 里 int[2] 不可赋值、不能直接 std::sort，故改用 std::array<int,2>，
//   下标写法 tree[j][0] / tree[j][1] 保持不变。
//   Java 依赖「静态数组默认 0」提供 dp[i][0] = dp[0][j] = 0 的边界，
//   这里在 compute() 开头显式清零这两条边，多次调用也不会串数据。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_CuttingTree {

    // 树的个数、天数最大值，不超过的量
    static const int MAXN = 251;

    // 树的编号为1 ~ n
    // tree[i][0] : 第i棵树第一天的初始重量
    // tree[i][1] : 第i棵树每天的增长重量
    inline static array<int, 2> tree[MAXN];

    // dp[i][j] : 在j天内，从前i棵树中选若干棵树进行砍伐，最大收益是多少
    inline static int dp[MAXN][MAXN];

    inline static int t, n, m;

    // 讲解073 - 01背包
    static int compute() {
        // 树的初始重量不决定树的顺序，因为任何树砍了，就获得固定的初始量，和砍伐的顺序无关
        // 根据增长速度排序，增长量小的在前，增长量大的在后
        // 认为越靠后的树，越要尽量晚的砍伐，课上的重点内容
        sort(tree + 1, tree + n + 1,
             [](const array<int, 2>& o1, const array<int, 2>& o2) { return o1[1] < o2[1]; });
        // dp[0][...] = 0 : 表示如果没有树，不管过去多少天，收益都是0
        // dp[...][0] = 0 : 表示不管有几棵树，没有时间砍树，收益都是0
        for (int i = 0; i <= n; i++) {
            dp[i][0] = 0;
        }
        for (int j = 0; j <= m; j++) {
            dp[0][j] = 0;
        }
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                dp[i][j] = max(dp[i - 1][j], dp[i - 1][j - 1] + tree[i][0] + tree[i][1] * (j - 1));
            }
        }
        return dp[n][m];
    }
};

#ifndef NO_MAIN
int main() {
    // 原 Java 的输入输出处理：BufferedReader + StreamTokenizer，
    // 这里用关闭同步的 cin，读入格式完全一致。
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> Code05_CuttingTree::t)) {
        return 0;
    }
    for (int i = 1; i <= Code05_CuttingTree::t; i++) {
        cin >> Code05_CuttingTree::n;
        cin >> Code05_CuttingTree::m;
        for (int j = 1; j <= Code05_CuttingTree::n; j++) {
            cin >> Code05_CuttingTree::tree[j][0];
        }
        for (int j = 1; j <= Code05_CuttingTree::n; j++) {
            cin >> Code05_CuttingTree::tree[j][1];
        }
        cout << Code05_CuttingTree::compute() << "\n";
    }
    return 0;
}
#endif