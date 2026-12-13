// ============================================================
// 第 108 集【扩展】树状数组原理、扩展、代码详解  ·  Code03_IndexTreeIntervalAddIntervalQuery
// 题目：树状数组范围增加、范围查询模版（P3372 【模板】线段树 1）
//   给定长度为 n 的数列，支持「[l,r] 每个数加 v」和「求 [l,r] 区间和」两种操作。
// 题目链接：https://www.luogu.com.cn/problem/P3372
// 原文件  ：src/class108/Code03_IndexTreeIntervalAddIntervalQuery.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_IndexTreeIntervalAddIntervalQuery.cpp -o Code03
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_IndexTreeIntervalAddIntervalQuery {

    static const int MAXN = 100001;

    // 维护原始数组的差分信息：Di
    inline static long long info1[MAXN];

    // 维护原始数组的差分加工信息：(i-1) * Di
    inline static long long info2[MAXN];

    inline static int n, m;

    static int lowbit(int i) {
        return i & -i;
    }

    static void add(long long tree[], int i, long long v) {
        while (i <= n) {
            tree[i] += v;
            i += lowbit(i);
        }
    }

    static long long sum(long long tree[], int i) {
        long long ans = 0;
        while (i > 0) {
            ans += tree[i];
            i -= lowbit(i);
        }
        return ans;
    }

    // 原始数组中[l..r]每个数值+v
    static void add(int l, int r, long long v) {
        add(info1, l, v);
        add(info1, r + 1, -v);
        add(info2, l, (l - 1) * v);
        add(info2, r + 1, -(r * v));
    }

    // 原始数组中[l..r]范围上的累加和
    static long long range(int l, int r) {
        return sum(info1, r) * r - sum(info2, r) - sum(info1, l - 1) * (l - 1) + sum(info2, l - 1);
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using T = Code03_IndexTreeIntervalAddIntervalQuery;
    cin >> T::n >> T::m;
    for (int i = 1; i <= T::n; i++) {
        long long cur;
        cin >> cur;
        T::add(i, i, cur);
    }
    for (int i = 1; i <= T::m; i++) {
        int op, l, r;
        cin >> op;
        if (op == 1) {
            long long v;
            cin >> l >> r >> v;
            T::add(l, r, v);
        } else {
            cin >> l >> r;
            cout << T::range(l, r) << '\n';
        }
    }
    return 0;
}
#endif