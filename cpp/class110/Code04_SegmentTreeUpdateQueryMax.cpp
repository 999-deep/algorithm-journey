// ============================================================
// 第 110 集【扩展】线段树专题1-线段树原理和代码详解  ·  Code04_SegmentTreeUpdateQueryMax
// 题目：线段树支持范围重置、范围查询（维护最大值）
//   区间 [l,r] 全部改成 v；查询区间 [l,r] 的最大值。
// 题目链接：无（课件这道题用对数器验证，没有提交链接）
// 原文件  ：src/class110/Code04_SegmentTreeUpdateQueryMax.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_SegmentTreeUpdateQueryMax.cpp -o Code04
// 说明    ：main 就是原 java 的对数器（n=1000、v=2000、t=5000000）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_SegmentTreeUpdateQueryMax {

    static const int MAXN = 100001;

    // 原 java：long[] arr / max / change / boolean[] update
    // 注意两点：
    //   1）成员数组 max 会遮蔽 std::max，成员函数里调标准库的 max 必须写 std::max；
    //   2）数据成员 update 和成员函数 update 不能同名，布尔标记数组改名 hasUpdate。
    inline static long long arr[MAXN];
    inline static long long max[MAXN << 2];
    inline static long long change[MAXN << 2];
    inline static bool hasUpdate[MAXN << 2];

    static void up(int i) {
        max[i] = std::max(max[i << 1], max[i << 1 | 1]);
    }

    static void down(int i) {
        if (hasUpdate[i]) {
            lazy(i << 1, change[i]);
            lazy(i << 1 | 1, change[i]);
            hasUpdate[i] = false;
        }
    }

    // 整段被重置成 v，最大值自然是 v
    static void lazy(int i, long long v) {
        max[i] = v;
        change[i] = v;
        hasUpdate[i] = true;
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
        change[i] = 0;
        hasUpdate[i] = false;
    }

    static void update(int jobl, int jobr, long long jobv, int l, int r, int i) {
        if (jobl <= l && r <= jobr) {
            lazy(i, jobv);
        } else {
            down(i);
            int mid = (l + r) >> 1;
            if (jobl <= mid) {
                update(jobl, jobr, jobv, l, mid, i << 1);
            }
            if (jobr > mid) {
                update(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
            }
            up(i);
        }
    }

    static long long query(int jobl, int jobr, int l, int r, int i) {
        if (jobl <= l && r <= jobr) {
            return max[i];
        }
        down(i);
        int mid = (l + r) >> 1;
        long long ans = LLONG_MIN;
        if (jobl <= mid) {
            ans = std::max(ans, query(jobl, jobr, l, mid, i << 1));
        }
        if (jobr > mid) {
            ans = std::max(ans, query(jobl, jobr, mid + 1, r, i << 1 | 1));
        }
        return ans;
    }

    // 生成随机值填入arr数组
    // 为了验证
    static void randomArray(int n, int v) {
        for (int i = 1; i <= n; i++) {
            arr[i] = (long long)((double)rand() / (RAND_MAX + 1.0) * v);
        }
    }

    // 验证结构的更新
    // 暴力更新
    // 为了验证
    static void checkUpdate(long long* check, int jobl, int jobr, long long jobv) {
        for (int i = jobl; i <= jobr; i++) {
            check[i] = jobv;
        }
    }

    // 验证结构的查询
    // 暴力查询
    // 为了验证
    static long long checkQuery(const long long* check, int jobl, int jobr) {
        long long ans = LLONG_MIN;
        for (int i = jobl; i <= jobr; i++) {
            ans = std::max(ans, check[i]);
        }
        return ans;
    }
};

#ifndef NO_MAIN
// 对数器逻辑
// 展示了线段树的建立和使用
// 使用验证结构来检查线段树是否正常工作
int main() {
    srand(110);
    typedef Code04_SegmentTreeUpdateQueryMax T;
    cout << "测试开始\n";
    int n = 1000;
    int v = 2000;
    int t = 5000000;
    // 生成随机值填入arr数组
    T::randomArray(n, v);
    // 建立线段树
    T::build(1, n, 1);
    // 生成验证的结构
    vector<long long> check(n + 1);
    for (int i = 1; i <= n; i++) {
        check[i] = T::arr[i];
    }
    for (int i = 1; i <= t; i++) {
        // 生成操作类型
        // op = 0 更新操作
        // op = 1 查询操作
        int op = (int)(rand() % 2);
        // 下标从1开始，不从0开始，生成两个随机下标
        int a = (int)(rand() % n) + 1;
        int b = (int)(rand() % n) + 1;
        // 确保jobl <= jobr
        int jobl = min(a, b);
        int jobr = max(a, b);
        if (op == 0) {
            // 更新操作
            // 线段树、验证结构同步更新
            int jobv = (int)(rand() % (v * 2 + 1)) - v;
            T::update(jobl, jobr, jobv, 1, n, 1);
            T::checkUpdate(check.data(), jobl, jobr, jobv);
        } else {
            // 查询操作
            // 线段树、验证结构同步查询
            // 比对答案
            long long ans1 = T::query(jobl, jobr, 1, n, 1);
            long long ans2 = T::checkQuery(check.data(), jobl, jobr);
            if (ans1 != ans2) {
                cout << "出错了!\n";
            }
        }
    }
    cout << "测试结束\n";
    return 0;
}
#endif