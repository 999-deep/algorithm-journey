// ============================================================
// 第 086 集【必备】动态规划中得到具体决策方案的技巧  ·  Code04_Diving1
// 题目：潜水的最大时间与方案（洛谷 P1759）
//   有 n 个工具，第 i 个有重量 a、阻力 b、能提升停留时间 c；
//   背包只能背总重量不超过 m、总阻力不超过 v 的工具，
//   求最久停留时间和下标字典序最小的方案（下标方案按 "1 120" < "1 2" 的字符串序比较）。
// 题目链接：https://www.luogu.com.cn/problem/P1759
// 原文件  ：src/class086/Code04_Diving1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Diving1.cpp -o Code04_1
// ============================================================
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过
#include <bits/stdc++.h>
using namespace std;

// 讲解069 - 多维费用背包
// 不做空间压缩的版本
// 无法通过全部测试用例
// 这个题必须做空间压缩
// 空间压缩的实现在Code04_Diving2
struct Code04_Diving1 {

    static const int MAXN = 101;

    static const int MAXM = 201;

    inline static int a[MAXN];

    inline static int b[MAXN];

    inline static int c[MAXN];

    inline static int dp[MAXN][MAXM][MAXM];

    // 原 Java 是 String[MAXN][MAXM][MAXM]。C++ 的 std::string 一个就要 32 字节，
    // 固定开 101*201*201 个是 130MB，所以这里按实际数据规模动态申请，
    // 索引方式仍然是 path[i][j][k]，空串等价于原版的 null。
    inline static vector<vector<vector<string>>> path;

    inline static int m, v, n;

    static void build() {
        for (int i = 1; i <= n; i++) {
            for (int j = 0; j <= m; j++) {
                for (int k = 0; k <= v; k++) {
                    dp[i][j][k] = 0;
                }
            }
        }
        path.assign(n + 1, vector<vector<string>>(m + 1, vector<string>(v + 1)));
    }

    // 普通版本的多维费用背包
    // 为了好懂先实现不进行空间压缩的版本
    static void compute() {
        string p2;
        for (int i = 1; i <= n; i++) {
            for (int j = 0; j <= m; j++) {
                for (int k = 0; k <= v; k++) {
                    // 可能性1 : 不要i位置的货
                    // 先把可能性1的答案设置上
                    // 包括dp信息和path信息
                    dp[i][j][k] = dp[i - 1][j][k];
                    path[i][j][k] = path[i - 1][j][k];
                    if (j >= a[i] && k >= b[i]) {
                        // 可能性2 : 要i位置的货
                        // 那么需要:
                        // 背包总重量限制j >= a[i]
                        // 背包总阻力限制k >= b[i]
                        // 然后选了i位置的货，就可以获得收益c[i]了
                        // 可能性2收益 : dp[i-1][j-a[i]][k-b[i]] + c[i]
                        // 可能性2路径(p2) : path[i-1][j-a[i]][k-b[i]] + " " + i
                        if (path[i - 1][j - a[i]][k - b[i]].empty()) {
                            p2 = to_string(i);
                        } else {
                            p2 = path[i - 1][j - a[i]][k - b[i]] + " " + to_string(i);
                        }
                        if (dp[i][j][k] < dp[i - 1][j - a[i]][k - b[i]] + c[i]) {
                            dp[i][j][k] = dp[i - 1][j - a[i]][k - b[i]] + c[i];
                            path[i][j][k] = p2;
                        } else if (dp[i][j][k] == dp[i - 1][j - a[i]][k - b[i]] + c[i]) {
                            if (p2 < path[i][j][k]) {
                                // 如果可能性2的路径，字典序小于，可能性1的路径
                                // 那么把路径设置成可能性2的路径
                                path[i][j][k] = p2;
                            }
                        }
                    }
                }
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // 原 Java 用 StreamTokenizer + EOF 循环，可以连续处理多组
    while (cin >> Code04_Diving1::m) {
        cin >> Code04_Diving1::v >> Code04_Diving1::n;
        Code04_Diving1::build();
        for (int i = 1; i <= Code04_Diving1::n; i++) {
            cin >> Code04_Diving1::a[i] >> Code04_Diving1::b[i] >> Code04_Diving1::c[i];
        }
        Code04_Diving1::compute();
        cout << Code04_Diving1::dp[Code04_Diving1::n][Code04_Diving1::m][Code04_Diving1::v] << '\n';
        // 原版 path 为 null 时 println 会输出 "null"，这里保持一致
        const string& p = Code04_Diving1::path[Code04_Diving1::n][Code04_Diving1::m][Code04_Diving1::v];
        cout << (p.empty() ? string("null") : p) << '\n';
    }
    return 0;
}
#endif