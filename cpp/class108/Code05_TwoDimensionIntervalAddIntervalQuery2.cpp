// ============================================================
// 第 108 集【扩展】树状数组原理、扩展、代码详解  ·  Code05_TwoDimensionIntervalAddIntervalQuery2
// 题目：P4514 上帝造题的七分钟（二维范围加、二维范围求和）
//   同一题的第二版实现：原文件给的是被注释掉的 C++ 版本，逻辑和 java 版本完全一样。
// 题目链接：https://www.luogu.com.cn/problem/P4514
// 原文件  ：src/class108/Code05_TwoDimensionIntervalAddIntervalQuery2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_TwoDimensionIntervalAddIntervalQuery2.cpp -o Code05_2
// 说明    ：原 java 文件整篇是一段注释掉的 C++ 代码，下面先原样保留那段注释，
//           再把同一份逻辑写成可编译的 struct（函数名、变量名与原版一致）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// ---- 以下为原文件注释内容，原样保留 ----
// 二维数组上范围增加、范围查询，使用树状数组的模版(C++)
// 测试链接 : https://www.luogu.com.cn/problem/P4514
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例

//#include <cstdio>
//using namespace std;
//
//const int MAXN = 2050;
//const int MAXM = 2050;
//int info1[MAXN][MAXM], info2[MAXN][MAXM], info3[MAXN][MAXM], info4[MAXN][MAXM];
//int n, m;
//
//int lowbit(int i) {
//    return i & -i;
//}
//
//void add(int x, int y, int v) {
//    int v1 = v;
//    int v2 = x * v;
//    int v3 = y * v;
//    int v4 = x * y * v;
//    for (int i = x; i <= n; i += lowbit(i)) {
//        for (int j = y; j <= m; j += lowbit(j)) {
//            info1[i][j] += v1;
//            info2[i][j] += v2;
//            info3[i][j] += v3;
//            info4[i][j] += v4;
//        }
//    }
//}
//
//int sum(int x, int y) {
//    int ans = 0;
//    for (int i = x; i > 0; i -= lowbit(i)) {
//        for (int j = y; j > 0; j -= lowbit(j)) {
//            ans += (x + 1) * (y + 1) * info1[i][j] - (y + 1) * info2[i][j] - (x + 1) * info3[i][j] + info4[i][j];
//        }
//    }
//    return ans;
//}
//
//void add(int a, int b, int c, int d, int v) {
//    add(a, b, v);
//    add(c + 1, d + 1, v);
//    add(a, d + 1, -v);
//    add(c + 1, b, -v);
//}
//
//int range(int a, int b, int c, int d) {
//    return sum(c, d) - sum(a - 1, d) - sum(c, b - 1) + sum(a - 1, b - 1);
//}
//
//int main() {
//    char op;
//    int a, b, c, d, v;
//    scanf("%s", &op);
//    scanf("%d%d", &n, &m);
//    while (scanf("%s", &op) != EOF) {
//        if (op == 'X') {
//            scanf("%d%d", &n, &m);
//        } else if (op == 'L') {
//            scanf("%d%d%d%d%d", &a, &b, &c, &d, &v);
//            add(a, b, c, d, v);
//        } else {
//            scanf("%d%d%d%d", &a, &b, &c, &d);
//            printf("%d\n", range(a, b, c, d));
//        }
//    }
//    return 0;
//}
// ---- 原文件注释内容结束 ----

// 保留原 Java 类名
struct Code05_TwoDimensionIntervalAddIntervalQuery2 {

    static const int MAXN = 2050;

    static const int MAXM = 2050;

    // 维护信息 : d[i][j]
    inline static int info1[MAXN][MAXM];

    // 维护信息 : d[i][j] * i
    inline static int info2[MAXN][MAXM];

    // 维护信息 : d[i][j] * j
    inline static int info3[MAXN][MAXM];

    // 维护信息 : d[i][j] * i * j
    inline static int info4[MAXN][MAXM];

    inline static int n, m;

    static int lowbit(int i) {
        return i & -i;
    }

    static void add(int x, int y, int v) {
        int v1 = v;
        int v2 = x * v;
        int v3 = y * v;
        int v4 = x * y * v;
        for (int i = x; i <= n; i += lowbit(i)) {
            for (int j = y; j <= m; j += lowbit(j)) {
                info1[i][j] += v1;
                info2[i][j] += v2;
                info3[i][j] += v3;
                info4[i][j] += v4;
            }
        }
    }

    // 以(1,1)左上角，以(x,y)右下角
    static int sum(int x, int y) {
        int ans = 0;
        for (int i = x; i > 0; i -= lowbit(i)) {
            for (int j = y; j > 0; j -= lowbit(j)) {
                ans += (x + 1) * (y + 1) * info1[i][j] - (y + 1) * info2[i][j] - (x + 1) * info3[i][j] + info4[i][j];
            }
        }
        return ans;
    }

    static void add(int a, int b, int c, int d, int v) {
        add(a, b, v);
        add(a, d + 1, -v);
        add(c + 1, b, -v);
        add(c + 1, d + 1, v);
    }

    static int range(int a, int b, int c, int d) {
        return sum(c, d) - sum(a - 1, d) - sum(c, b - 1) + sum(a - 1, b - 1);
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using T = Code05_TwoDimensionIntervalAddIntervalQuery2;
    string op;
    int a, b, c, d, v;
    while (cin >> op) {
        if (op == "X") {
            cin >> T::n >> T::m;
        } else if (op == "L") {
            cin >> a >> b >> c >> d >> v;
            T::add(a, b, c, d, v);
        } else {
            cin >> a >> b >> c >> d;
            cout << T::range(a, b, c, d) << '\n';
        }
    }
    return 0;
}
#endif