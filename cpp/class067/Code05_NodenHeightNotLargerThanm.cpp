// ============================================================
// 第 067 集【必备】从递归入手二维动态规划  ·  Code05_NodenHeightNotLargerThanm
// 题目：节点数为 n 高度不大于 m 的二叉树个数（牛客）
//   有 n 个节点，求有多少个不同结构的二叉树满足节点个数为 n 且高度不超过 m，
//   答案对 1000000007 取模。
// 题目链接：https://www.nowcoder.com/practice/aaefe5896cce4204b276e213e725f3ea
// 原文件  ：src/class067/Code05_NodenHeightNotLargerThanm.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_NodenHeightNotLargerThanm.cpp -o Code05
// 说明    ：ACM 模式，提交时把 struct 名改成 Main（原 java 注释也这么写）。
//           三版：记忆化搜索 -> 严格位置依赖 dp -> 空间压缩
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 节点数为n高度不大于m的二叉树个数
// 现在有n个节点，计算出有多少个不同结构的二叉树
// 满足节点个数为n且树的高度不超过m的方案
// 因为答案很大，所以答案需要模上1000000007后输出
// 测试链接 : https://www.nowcoder.com/practice/aaefe5896cce4204b276e213e725f3ea
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下所有代码，把主类名改成Main，可以直接通过

// 保留原 Java 类名（提交牛客时改名 Main）
struct Code05_NodenHeightNotLargerThanm {

    static const int MAXN = 51;

    static const int MOD = 1000000007;

    // 记忆化搜索
    inline static long long dp1[MAXN][MAXN];

    // 二叉树节点数为n
    // 高度不能超过m
    // 结构数返回
    // 记忆化搜索
    static int compute1(int n, int m) {
        // 原 Java 用 static{} 块把 dp1 全部填 -1；
        // C++ 里挪到首次调用时做一次，语义完全相同
        static bool inited = [] {
            for (int i = 0; i < MAXN; i++) {
                for (int j = 0; j < MAXN; j++) {
                    dp1[i][j] = -1;
                }
            }
            return true;
        }();
        (void)inited;
        if (n == 0) {
            return 1;
        }
        // n > 0
        if (m == 0) {
            return 0;
        }
        if (dp1[n][m] != -1) {
            return (int)dp1[n][m];
        }
        long long ans = 0;
        // n个点，头占掉1个
        for (int k = 0; k < n; k++) {
            // 一共n个节点，头节点已经占用了1个名额
            // 如果左树占用k个，那么右树就占用i-k-1个
            ans = (ans + (long long)compute1(k, m - 1) * compute1(n - k - 1, m - 1) % MOD) % MOD;
        }
        dp1[n][m] = ans;
        return (int)ans;
    }

    // 严格位置依赖的动态规划
    inline static long long dp2[MAXN][MAXN];

    static int compute2(int n, int m) {
        for (int j = 0; j <= m; j++) {
            dp2[0][j] = 1;
        }
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                dp2[i][j] = 0;
                for (int k = 0; k < i; k++) {
                    // 一共i个节点，头节点已经占用了1个名额
                    // 如果左树占用k个，那么右树就占用i-k-1个
                    dp2[i][j] = (dp2[i][j] + dp2[k][j - 1] * dp2[i - k - 1][j - 1] % MOD) % MOD;
                }
            }
        }
        return (int)dp2[n][m];
    }

    // 空间压缩
    inline static long long dp3[MAXN];

    static int compute3(int n, int m) {
        dp3[0] = 1;
        for (int i = 1; i <= n; i++) {
            dp3[i] = 0;
        }
        for (int j = 1; j <= m; j++) {
            // 根据依赖，一定要先枚举列
            for (int i = n; i >= 1; i--) {
                // 再枚举行，而且i不需要到达0，i>=1即可
                dp3[i] = 0;
                for (int k = 0; k < i; k++) {
                    // 枚举
                    dp3[i] = (dp3[i] + dp3[k] * dp3[i - k - 1] % MOD) % MOD;
                }
            }
        }
        return (int)dp3[n];
    }
};

#ifndef NO_MAIN
// 原 java main：循环读到文件尾，每组 n m 输出一行
int main() {
    // 原 java 用 StreamTokenizer 读，这里用 cin 关同步，等价于高效读入
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    while (cin >> n >> m) {
        cout << Code05_NodenHeightNotLargerThanm::compute3(n, m) << "\n";
    }
    return 0;
}
#endif