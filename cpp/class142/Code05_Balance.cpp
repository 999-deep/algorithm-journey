// ============================================================
// 第 142 集【扩展】负环和差分约束  ·  Code05_Balance
// 题目：天平（洛谷 P2474）
//   n 个砝码，重量只能是 1/2/3 克；给定 n*n 的关系矩阵 s（+ - = ?）。
//   已知 a、b 一定放天平左边，另选两个砝码放右边，
//   统计「一定左边重 / 一定一样重 / 一定右边重」的方案数。
//   1 <= n <= 50
// 题目链接：https://www.luogu.com.cn/problem/P2474
// 原文件  ：src/class142/Code05_Balance.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_Balance.cpp -o Code05
// 提交时把结构体名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 原 java 注释逐条保留：
// 天平
// 一共有n个砝码，编号1~n，每个砝码的重量均为1克，或者2克，或者3克
// 砝码与砝码之间的关系是一个n * n的二维数组s
// s[i][j] == '+'，砝码i比砝码j重        s[i][j] == '-'，砝码i比砝码j轻
// s[i][j] == '='，砝码i和砝码j重量一样   s[i][j] == '?'，砝码i和砝码j关系未知
// 数据保证至少存在一种情况符合该矩阵
// 给定编号为a和b的砝码，这两个砝码一定会放在天平的左边，你要另选两个砝码放在天平右边
// 返回有多少种方法，一定让天平左边重(ans1)，一定让天平一样重(ans2)，一定让天平右边重(ans3)
// 1 <= n <= 50
// 测试链接 : https://www.luogu.com.cn/problem/P2474
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 保留原 Java 类名
struct Code05_Balance {

    static const int MAXN = 51;

    inline static int dmin[MAXN][MAXN];

    inline static int dmax[MAXN][MAXN];

    inline static char s[MAXN][MAXN];

    inline static int n, a, b;

    inline static int ans1, ans2, ans3;

    static void compute() {
        // 设置初始关系
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (s[i][j] == '=') {
                    dmin[i][j] = 0;
                    dmax[i][j] = 0;
                } else if (s[i][j] == '+') {
                    dmin[i][j] = 1;
                    dmax[i][j] = 2;
                } else if (s[i][j] == '-') {
                    dmin[i][j] = -2;
                    dmax[i][j] = -1;
                } else {
                    dmin[i][j] = -2;
                    dmax[i][j] = 2;
                }
            }
        }
        for (int i = 1; i <= n; i++) {
            dmin[i][i] = 0;
            dmax[i][i] = 0;
        }
        // 来自讲解065，Floyd算法
        for (int bridge = 1; bridge <= n; bridge++) {
            for (int i = 1; i <= n; i++) {
                for (int j = 1; j <= n; j++) {
                    dmin[i][j] = max(dmin[i][j], dmin[i][bridge] + dmin[bridge][j]);
                    dmax[i][j] = min(dmax[i][j], dmax[i][bridge] + dmax[bridge][j]);
                }
            }
        }
        // 统计答案
        ans1 = ans2 = ans3 = 0;
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j < i; j++) {
                if (i != a && i != b && j != a && j != b) {
                    if (dmin[a][i] > dmax[j][b] || dmin[a][j] > dmax[i][b]) {
                        ans1++;
                    }
                    if (dmax[a][i] < dmin[j][b] || dmax[a][j] < dmin[i][b]) {
                        ans3++;
                    }
                    if (dmin[a][i] == dmax[a][i] && dmin[j][b] == dmax[j][b] && dmin[a][i] == dmin[j][b]) {
                        ans2++;
                    } else if (dmin[b][i] == dmax[b][i] && dmin[j][a] == dmax[j][a] && dmin[b][i] == dmin[j][a]) {
                        ans2++;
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

    using T = Code05_Balance;
    cin >> T::n >> T::a >> T::b;
    string line;
    for (int i = 1; i <= T::n; i++) {
        cin >> line;
        for (int j = 1; j <= T::n; j++) {
            T::s[i][j] = line[j - 1];
        }
    }
    T::compute();
    cout << T::ans1 << " " << T::ans2 << " " << T::ans3 << "\n";
    cout.flush();
    return 0;
}
#endif