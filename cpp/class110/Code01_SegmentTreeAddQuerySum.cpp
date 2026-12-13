// ============================================================
// 第 110 集【扩展】线段树专题1-线段树原理和代码详解  ·  Code01_SegmentTreeAddQuerySum
// 题目：线段树支持范围增加、范围查询（维护累加和）
//   给定 n 个数的数组，支持两种操作：
//   1 l r v：区间 [l,r] 上每个数加 v；2 l r：输出区间 [l,r] 的累加和。
// 题目链接：https://www.luogu.com.cn/problem/P3372
// 原文件  ：src/class110/Code01_SegmentTreeAddQuerySum.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_SegmentTreeAddQuerySum.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_SegmentTreeAddQuerySum {

    static const int MAXN = 100001;

    // 原 java：public static long[] arr = new long[MAXN];
    //         public static long[] sum = new long[MAXN << 2];
    //         public static long[] add = new long[MAXN << 2];
    // 注意：C++ 同一个类里不能既有数据成员 add 又有成员函数 add（Java 的字段和方法是两个
    //       命名空间，可以同名），所以懒信息数组改名为 addTag，方法名 add 与语义完全保留。
    inline static long long arr[MAXN];
    inline static long long sum[MAXN << 2];
    inline static long long addTag[MAXN << 2];

    // 累加和信息的汇总
    static void up(int i) {
        // 父范围的累加和 = 左范围累加和 + 右范围累加和
        sum[i] = sum[i << 1] + sum[i << 1 | 1];
    }

    // 懒信息的下发
    static void down(int i, int ln, int rn) {
        if (addTag[i] != 0) {
            // 发左
            lazy(i << 1, addTag[i], ln);
            // 发右
            lazy(i << 1 | 1, addTag[i], rn);
            // 父范围懒信息清空
            addTag[i] = 0;
        }
    }

    // 当前来到l~r范围，对应的信息下标是i，范围上数字的个数是n = r-l+1
    // 现在收到一个懒更新任务 : l~r范围上每个数字增加v
    // 这个懒更新任务有可能是任务范围把当前线段树范围全覆盖导致的
    // 也有可能是父范围的懒信息下发下来的
    // 总之把线段树当前范围的sum数组和add数组调整好
    // 就不再继续往下下发了，懒住了
    static void lazy(int i, long long v, int n) {
        sum[i] += v * n;
        addTag[i] += v;
    }

    // 建树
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
    }

    // 范围修改
    // jobl ~ jobr范围上每个数字增加jobv
    static void add(int jobl, int jobr, long long jobv, int l, int r, int i) {
        if (jobl <= l && r <= jobr) {
            lazy(i, jobv, r - l + 1);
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

    // 查询累加和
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
};

#ifndef NO_MAIN
// 读入输出沿用原 java 的高效写法（BufferedReader + StreamTokenizer + PrintWriter），
// C++ 里等价物就是关掉同步的 cin / cout。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) {
        return 0;
    }
    for (int i = 1; i <= n; i++) {
        cin >> Code01_SegmentTreeAddQuerySum::arr[i];
    }
    Code01_SegmentTreeAddQuerySum::build(1, n, 1);
    long long jobv;
    for (int i = 1, op, jobl, jobr; i <= m; i++) {
        cin >> op;
        if (op == 1) {
            cin >> jobl >> jobr >> jobv;
            Code01_SegmentTreeAddQuerySum::add(jobl, jobr, jobv, 1, n, 1);
        } else {
            cin >> jobl >> jobr;
            cout << Code01_SegmentTreeAddQuerySum::query(jobl, jobr, 1, n, 1) << "\n";
        }
    }
    cout.flush();
    return 0;
}
#endif