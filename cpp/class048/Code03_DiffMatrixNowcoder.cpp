// ============================================================
// 第 048 集【必备】二维前缀和、二维差分、离散化技巧  ·  Code03_DiffMatrixNowcoder
// 题目：二维差分模版（牛客）
//   给定 n*m 的初始矩阵，q 次操作，每次把子矩阵每个数加 k，输出最终矩阵。
// 题目链接：https://www.nowcoder.com/practice/50e1a93989df42efb0b1dec386fb4ccc
// 原文件  ：src/class048/Code03_DiffMatrixNowcoder.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_DiffMatrixNowcoder.cpp -o Code03N
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           数据范围大，累加和会爆 int，所以原 java 用 long[][]，这里用 long long。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_DiffMatrixNowcoder {

    static const int MAXN = 1005;
    static const int MAXM = 1005;

    inline static long long diff[MAXN][MAXM];

    inline static int n, m, q;

    static void add(int a, int b, int c, int d, long long k) {
        diff[a][b] += k;
        diff[c + 1][b] -= k;
        diff[a][d + 1] -= k;
        diff[c + 1][d + 1] += k;
    }

    static void build() {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                diff[i][j] += diff[i - 1][j] + diff[i][j - 1] - diff[i - 1][j - 1];
            }
        }
    }

    static void clear() {
        for (int i = 1; i <= n + 1; i++) {
            for (int j = 1; j <= m + 1; j++) {
                diff[i][j] = 0;
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code03_DiffMatrixNowcoder;
    while (cin >> C::n >> C::m >> C::q) {
        // 初始矩阵：一个点的加法就是 add(i, j, i, j, 值)，正好是二维差分的用法
        for (int i = 1; i <= C::n; i++) {
            for (int j = 1; j <= C::m; j++) {
                int v;
                cin >> v;
                C::add(i, j, i, j, v);
            }
        }
        for (int i = 1, a, b, c, d, k; i <= C::q; i++) {
            cin >> a >> b >> c >> d >> k;
            C::add(a, b, c, d, k);
        }
        C::build();
        for (int i = 1; i <= C::n; i++) {
            cout << C::diff[i][1];
            for (int j = 2; j <= C::m; j++) {
                cout << ' ' << C::diff[i][j];
            }
            cout << '\n';
        }
        C::clear();
    }
    return 0;
}
#endif