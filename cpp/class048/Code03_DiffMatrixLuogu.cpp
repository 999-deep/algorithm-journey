// ============================================================
// 第 048 集【必备】二维前缀和、二维差分、离散化技巧  ·  Code03_DiffMatrixLuogu
// 题目：二维差分模版（洛谷 P3397 地毯）
//   n*n 的方格上铺 q 块地毯，每块给出左上角、右下角，求每格被覆盖的次数。
// 题目链接：https://www.luogu.com.cn/problem/P3397
// 原文件  ：src/class048/Code03_DiffMatrixLuogu.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_DiffMatrixLuogu.cpp -o Code03
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_DiffMatrixLuogu {

    static const int MAXN = 1002;

    inline static int diff[MAXN][MAXN];

    inline static int n, q;

    static void add(int a, int b, int c, int d, int k) {
        diff[a][b] += k;
        diff[c + 1][b] -= k;
        diff[a][d + 1] -= k;
        diff[c + 1][d + 1] += k;
    }

    static void build() {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                diff[i][j] += diff[i - 1][j] + diff[i][j - 1] - diff[i - 1][j - 1];
            }
        }
    }

    static void clear() {
        for (int i = 1; i <= n + 1; i++) {
            for (int j = 1; j <= n + 1; j++) {
                diff[i][j] = 0;
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    // 原 java 用 StreamTokenizer，这里用关同步的 cin，等价且够快
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code03_DiffMatrixLuogu;
    int a, b, c, d;
    while (cin >> C::n >> C::q) {
        for (int i = 1; i <= C::q; i++) {
            cin >> a >> b >> c >> d;
            C::add(a, b, c, d, 1);
        }
        C::build();
        for (int i = 1; i <= C::n; i++) {
            cout << C::diff[i][1];
            for (int j = 2; j <= C::n; j++) {
                cout << ' ' << C::diff[i][j];
            }
            cout << '\n';
        }
        C::clear();
    }
    return 0;
}
#endif