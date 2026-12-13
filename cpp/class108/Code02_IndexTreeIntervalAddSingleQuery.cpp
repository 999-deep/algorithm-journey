// ============================================================
// 第 108 集【扩展】树状数组原理、扩展、代码详解  ·  Code02_IndexTreeIntervalAddSingleQuery
// 题目：树状数组范围增加、单点查询模版（P3368 【模板】树状数组 2）
//   给定长度为 n 的数列，支持「[l,r] 每个数加 v」和「查询第 i 个数」两种操作。
// 题目链接：https://www.luogu.com.cn/problem/P3368
// 原文件  ：src/class108/Code02_IndexTreeIntervalAddSingleQuery.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_IndexTreeIntervalAddSingleQuery.cpp -o Code02
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_IndexTreeIntervalAddSingleQuery {

    static const int MAXN = 500002;

    // 树状数组不维护原数组的信息，维护原数组的差分信息
    // 注意下标一定从1开始，不从0开始
    inline static int tree[MAXN];

    inline static int n, m;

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
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using T = Code02_IndexTreeIntervalAddSingleQuery;
    cin >> T::n >> T::m;
    for (int i = 1, v; i <= T::n; i++) {
        cin >> v;
        T::add(i, v);
        T::add(i + 1, -v);
    }
    for (int i = 1; i <= T::m; i++) {
        int op;
        cin >> op;
        if (op == 1) {
            int l, r, v;
            cin >> l >> r >> v;
            T::add(l, v);
            T::add(r + 1, -v);
        } else {
            int index;
            cin >> index;
            cout << T::sum(index) << '\n';
        }
    }
    return 0;
}
#endif