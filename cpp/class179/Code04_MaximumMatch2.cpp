// ============================================================
// 第 179 集 莫队专题4-莫队综合应用 · Code04_MaximumMatch2
// 题目：区间最大匹配（作者提供的 C++ 版本）· 洛谷 P4477
//   原 java 文件里是一整段被注释掉的 C++ 代码，这里还原成可编译的 .cpp。
//   逻辑与 Code04_MaximumMatch1 完全一样，输入输出用 cin / cout。
//   1 <= n <= 152501，1 <= m、q <= 52501，1 <= a[i]、b[i]、z <= 1e9
// 题目链接：https://www.luogu.com.cn/problem/P4477
// 原文件  ：src/class179/Code04_MaximumMatch2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_MaximumMatch2.cpp -o Code04_MaximumMatch2
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 区间最大匹配，C++版
// 给定长度为n的数组a、长度为m的数组b、一个正数z
// 数组a中数字x、数组b中数字y，如果x + y <= z，那么构成一个匹配
// 已经匹配的数字，不可以重复使用，一共有q条查询，格式如下
// 查询 l r : 数组b[l..r]范围上的数字，随意选择数组a中的数字，打印最多匹配数
// 1 <= n <= 152501
// 1 <= m、q <= 52501
// 1 <= a[i]、b[i]、z <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P4477

// 保留原 Java 类名
struct Code04_MaximumMatch2 {

    struct Query {
        int l, r, id;
    };

    static const int MAXN = 152502;

    static const int MAXM = 52502;

    static const int MAXQ = 52502;

    inline static int n, m, z, q;

    inline static int a[MAXN];

    inline static int b[MAXM];

    inline static Query query[MAXQ];

    inline static int bi[MAXM];

    inline static int match[MAXN << 2];

    inline static int resta[MAXN << 2];

    inline static int overb[MAXN << 2];

    inline static int ans[MAXQ];

    static bool QueryCmp(const Query& x, const Query& y) {
        if (bi[x.l] != bi[y.l]) {
            return bi[x.l] < bi[y.l];
        }
        if (bi[x.l] & 1) {
            return x.r < y.r;
        } else {
            return x.r > y.r;
        }
    }

    static void up(int i) {
        int l = i << 1;
        int r = i << 1 | 1;
        int newMatch = min(resta[l], overb[r]);
        resta[i] = resta[l] + resta[r] - newMatch;
        overb[i] = overb[l] + overb[r] - newMatch;
        match[i] = match[l] + match[r] + newMatch;
    }

    static void build(int l, int r, int i) {
        if (l == r) {
            match[i] = 0;
            resta[i] = 1;
            overb[i] = 0;
        } else {
            int mid = (l + r) >> 1;
            build(l, mid, i << 1);
            build(mid + 1, r, i << 1 | 1);
            up(i);
        }
    }

    static void add(int jobv, int l, int r, int i) {
        if (l == r) {
            if (resta[i] == 1) {
                match[i] = 1;
                resta[i] = 0;
            } else {
                overb[i]++;
            }
        } else {
            int mid = (l + r) >> 1;
            if (jobv + a[mid + 1] <= z) {
                add(jobv, mid + 1, r, i << 1 | 1);
            } else if (jobv + a[l] <= z) {
                add(jobv, l, mid, i << 1);
            }
            up(i);
        }
    }

    static void del(int jobv, int l, int r, int i) {
        if (l == r) {
            if (overb[i] > 0) {
                overb[i]--;
            } else {
                match[i] = 0;
                resta[i] = 1;
            }
        } else {
            int mid = (l + r) >> 1;
            if (jobv + a[mid + 1] <= z) {
                del(jobv, mid + 1, r, i << 1 | 1);
            } else if (jobv + a[l] <= z) {
                del(jobv, l, mid, i << 1);
            }
            up(i);
        }
    }

    static void prepare() {
        sort(a + 1, a + n + 1);
        int blen = (int) sqrt(m);
        for (int i = 1; i <= m; i++) {
            bi[i] = (i - 1) / blen + 1;
        }
        sort(query + 1, query + q + 1, QueryCmp);
        build(1, n, 1);
    }

    static void compute() {
        int winl = 1, winr = 0;
        for (int i = 1; i <= q; i++) {
            int jobl = query[i].l;
            int jobr = query[i].r;
            int id = query[i].id;
            while (winl > jobl) {
                add(b[--winl], 1, n, 1);
            }
            while (winr < jobr) {
                add(b[++winr], 1, n, 1);
            }
            while (winl < jobl) {
                del(b[winl++], 1, n, 1);
            }
            while (winr > jobr) {
                del(b[winr--], 1, n, 1);
            }
            ans[id] = match[1];
        }
    }
};

#ifndef NO_MAIN
int main() {
    using C = Code04_MaximumMatch2;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> C::n >> C::m >> C::z;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::a[i];
    }
    for (int i = 1; i <= C::m; i++) {
        cin >> C::b[i];
    }
    cin >> C::q;
    for (int i = 1; i <= C::q; i++) {
        cin >> C::query[i].l >> C::query[i].r;
        C::query[i].id = i;
    }
    C::prepare();
    C::compute();
    for (int i = 1; i <= C::q; i++) {
        cout << C::ans[i] << '\n';
    }
    return 0;
}
#endif
