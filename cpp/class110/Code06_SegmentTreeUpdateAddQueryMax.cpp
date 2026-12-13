// ============================================================
// 第 110 集【扩展】线段树专题1-线段树原理和代码详解  ·  Code06_SegmentTreeUpdateAddQueryMax
// 题目：线段树同时支持范围重置、范围增加、范围查询（维护最大值）
//   1 l r v：区间重置为 v；2 l r v：区间每个数加 v；3 l r：输出区间最大值。
// 题目链接：https://www.luogu.com.cn/problem/P1253
// 原文件  ：src/class110/Code06_SegmentTreeUpdateAddQueryMax.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_SegmentTreeUpdateAddQueryMax.cpp -o Code06
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_SegmentTreeUpdateAddQueryMax {

    static const int MAXN = 1000001;

    // 原 java：long[] arr / max / add / change / boolean[] update
    // 注意两点：
    //   1）数据成员 add 和成员函数 add 不能同名 → 懒信息数组改名 addTag；
    //   2）数据成员 update 和成员函数 update 不能同名 → 布尔标记数组改名 hasUpdate。
    inline static long long arr[MAXN];
    inline static long long max[MAXN << 2];
    inline static long long addTag[MAXN << 2];
    inline static long long change[MAXN << 2];
    inline static bool hasUpdate[MAXN << 2];

    static void up(int i) {
        max[i] = std::max(max[i << 1], max[i << 1 | 1]);
    }

    // 懒信息下发：先发「重置」，再发「增加」
    static void down(int i) {
        if (hasUpdate[i]) {
            updateLazy(i << 1, change[i]);
            updateLazy(i << 1 | 1, change[i]);
            hasUpdate[i] = false;
        }
        if (addTag[i] != 0) {
            addLazy(i << 1, addTag[i]);
            addLazy(i << 1 | 1, addTag[i]);
            addTag[i] = 0;
        }
    }

    // 整段重置成 v：最大值就是 v，且之前的增加信息被彻底取消
    static void updateLazy(int i, long long v) {
        max[i] = v;
        addTag[i] = 0;
        change[i] = v;
        hasUpdate[i] = true;
    }

    // 整段增加 v：最大值 + v，重置信息保留
    static void addLazy(int i, long long v) {
        max[i] += v;
        addTag[i] += v;
    }

    static void build(int l, int r, int i) {
        if (l == r) {
            max[i] = arr[l];
        } else {
            int mid = (l + r) >> 1;
            build(l, mid, i << 1);
            build(mid + 1, r, i << 1 | 1);
            up(i);
        }
        addTag[i] = 0;
        change[i] = 0;
        hasUpdate[i] = false;
    }

    static void update(int jobl, int jobr, long long jobv, int l, int r, int i) {
        if (jobl <= l && r <= jobr) {
            updateLazy(i, jobv);
        } else {
            int mid = (l + r) >> 1;
            down(i);
            if (jobl <= mid) {
                update(jobl, jobr, jobv, l, mid, i << 1);
            }
            if (jobr > mid) {
                update(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
            }
            up(i);
        }
    }

    static void add(int jobl, int jobr, long long jobv, int l, int r, int i) {
        if (jobl <= l && r <= jobr) {
            addLazy(i, jobv);
        } else {
            int mid = (l + r) >> 1;
            down(i);
            if (jobl <= mid) {
                add(jobl, jobr, jobv, l, mid, i << 1);
            }
            if (jobr > mid) {
                add(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
            }
            up(i);
        }
    }

    static long long query(int jobl, int jobr, int l, int r, int i) {
        if (jobl <= l && r <= jobr) {
            return max[i];
        }
        int mid = (l + r) >> 1;
        down(i);
        long long ans = LLONG_MIN;
        if (jobl <= mid) {
            ans = std::max(ans, query(jobl, jobr, l, mid, i << 1));
        }
        if (jobr > mid) {
            ans = std::max(ans, query(jobl, jobr, mid + 1, r, i << 1 | 1));
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) {
        return 0;
    }
    for (int i = 1; i <= n; i++) {
        cin >> Code06_SegmentTreeUpdateAddQueryMax::arr[i];
    }
    Code06_SegmentTreeUpdateAddQueryMax::build(1, n, 1);
    long long jobv;
    for (int i = 1, op, jobl, jobr; i <= m; i++) {
        cin >> op;
        if (op == 1) {
            cin >> jobl >> jobr >> jobv;
            Code06_SegmentTreeUpdateAddQueryMax::update(jobl, jobr, jobv, 1, n, 1);
        } else if (op == 2) {
            cin >> jobl >> jobr >> jobv;
            Code06_SegmentTreeUpdateAddQueryMax::add(jobl, jobr, jobv, 1, n, 1);
        } else {
            cin >> jobl >> jobr;
            cout << Code06_SegmentTreeUpdateAddQueryMax::query(jobl, jobr, 1, n, 1) << "\n";
        }
    }
    cout.flush();
    return 0;
}
#endif