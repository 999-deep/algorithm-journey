// ============================================================
// 第 110 集【扩展】线段树专题1-线段树原理和代码详解  ·  Code05_SegmentTreeUpdateAddQuerySum
// 题目：线段树同时支持范围重置、范围增加、范围查询（维护累加和）
//   区间 [l,r] 全部改成 v；区间 [l,r] 上每个数加 v；查询区间 [l,r] 的累加和。
// 题目链接：无（课件这道题用对数器验证，没有提交链接）
// 原文件  ：src/class110/Code05_SegmentTreeUpdateAddQuerySum.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_SegmentTreeUpdateAddQuerySum.cpp -o Code05
// 说明    ：main 就是原 java 的对数器（n=1000、v=2000、t=5000000，三种操作随机）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_SegmentTreeUpdateAddQuerySum {

    static const int MAXN = 1000001;

    // 原 java：long[] arr / sum / add / change / boolean[] update
    // 注意两点：
    //   1）数据成员 add 和成员函数 add 不能同名 → 懒信息数组改名 addTag；
    //   2）数据成员 update 和成员函数 update 不能同名 → 布尔标记数组改名 hasUpdate。
    inline static long long arr[MAXN];
    inline static long long sum[MAXN << 2];
    inline static long long addTag[MAXN << 2];
    inline static long long change[MAXN << 2];
    inline static bool hasUpdate[MAXN << 2];

    static void up(int i) {
        sum[i] = sum[i << 1] + sum[i << 1 | 1];
    }

    // 懒信息下发：先发「重置」，再发「增加」
    // 因为语义上重置会把之前的增加全部抹掉，而增加是在重置的基础上叠加的
    static void down(int i, int ln, int rn) {
        if (hasUpdate[i]) {
            updateLazy(i << 1, change[i], ln);
            updateLazy(i << 1 | 1, change[i], rn);
            hasUpdate[i] = false;
        }
        if (addTag[i] != 0) {
            addLazy(i << 1, addTag[i], ln);
            addLazy(i << 1 | 1, addTag[i], rn);
            addTag[i] = 0;
        }
    }

    // 整段重置成 v：之前的增加信息必须清零（会被彻底取消）
    static void updateLazy(int i, long long v, int n) {
        sum[i] = v * n;
        addTag[i] = 0;
        change[i] = v;
        hasUpdate[i] = true;
    }

    // 整段增加 v：重置信息保留，增加信息累加
    static void addLazy(int i, long long v, int n) {
        sum[i] += v * n;
        addTag[i] += v;
    }

    static void build(int l, int r, int i) {
        if (l == r) {
            sum[i] = arr[l];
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
            updateLazy(i, jobv, r - l + 1);
        } else {
            int mid = (l + r) >> 1;
            down(i, mid - l + 1, r - mid);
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
            addLazy(i, jobv, r - l + 1);
        } else {
            int mid = (l + r) >> 1;
            down(i, mid - l + 1, r - mid);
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
            return sum[i];
        }
        int mid = (l + r) >> 1;
        down(i, mid - l + 1, r - mid);
        long long ans = 0;
        if (jobl <= mid) {
            ans += query(jobl, jobr, l, mid, i << 1);
        }
        if (jobr > mid) {
            ans += query(jobl, jobr, mid + 1, r, i << 1 | 1);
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

    // 验证结构的增加
    // 暴力增加
    // 为了验证
    static void checkAdd(long long* check, int jobl, int jobr, long long jobv) {
        for (int i = jobl; i <= jobr; i++) {
            check[i] += jobv;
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
        long long ans = 0;
        for (int i = jobl; i <= jobr; i++) {
            ans += check[i];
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
    typedef Code05_SegmentTreeUpdateAddQuerySum T;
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
        // op = 0 增加操作
        // op = 1 更新操作
        // op = 2 查询操作
        int op = (int)(rand() % 3);
        // 下标从1开始，不从0开始，生成两个随机下标
        int a = (int)(rand() % n) + 1;
        int b = (int)(rand() % n) + 1;
        // 确保jobl <= jobr
        int jobl = min(a, b);
        int jobr = max(a, b);
        if (op == 0) {
            // 增加操作
            // 线段树、验证结构同步增加
            int jobv = (int)(rand() % (v * 2 + 1)) - v;
            T::add(jobl, jobr, jobv, 1, n, 1);
            T::checkAdd(check.data(), jobl, jobr, jobv);
        } else if (op == 1) {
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