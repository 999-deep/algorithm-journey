// ============================================================
// 第 108 集【扩展】树状数组原理、扩展、代码详解  ·  Code01_IndexTreeSingleAddIntervalQuery
// 题目：树状数组单点增加、范围查询模版（P3374 【模板】树状数组 1）
//   给定长度为 n 的数列，支持「某个数加上 v」和「求 [l,r] 区间和」两种操作。
// 题目链接：https://www.luogu.com.cn/problem/P3374
// 原文件  ：src/class108/Code01_IndexTreeSingleAddIntervalQuery.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_IndexTreeSingleAddIntervalQuery.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_IndexTreeSingleAddIntervalQuery {

    static const int MAXN = 500001;

    // 原始数组的信息，根据课上说的关系，维护在树状数组中
    // 注意下标一定从1开始，不从0开始
    inline static int tree[MAXN];

    inline static int n, m;

    // 得到i最右侧的1的状态
    // 其他位都是0
    static int lowbit(int i) {
        return i & -i;
    }

    static void add(int i, int v) {
        while (i <= n) {
            tree[i] += v;
            i += lowbit(i);
        }
    }

    // 返回1~i范围累加和
    static int sum(int i) {
        int ans = 0;
        while (i > 0) {
            ans += tree[i];
            i -= lowbit(i);
        }
        return ans;
    }

    static int range(int l, int r) {
        return sum(r) - sum(l - 1);
    }
};

#ifndef NO_MAIN
// 提交 Luogu 时把 struct 名当成 Main 的外壳即可
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> Code01_IndexTreeSingleAddIntervalQuery::n >> Code01_IndexTreeSingleAddIntervalQuery::m;
    using T = Code01_IndexTreeSingleAddIntervalQuery;
    for (int i = 1, v; i <= T::n; i++) {
        cin >> v;
        T::add(i, v);
    }
    for (int i = 1, a, b, c; i <= T::m; i++) {
        cin >> a >> b >> c;
        if (a == 1) {
            T::add(b, c);
        } else {
            cout << T::range(b, c) << '\n';
        }
    }
    return 0;
}
#endif